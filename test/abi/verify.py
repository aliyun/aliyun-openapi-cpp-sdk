#!/usr/bin/env python3
"""Replace only the Core shared library beneath a prebuilt application and product SDK."""

import argparse
from collections import Counter
import hashlib
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import threading
from urllib.parse import parse_qs, urlsplit


BASELINE = '16ce598955191742e5f72b1e4dc18a8d8338df97'
HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent


def build(source, output, legacy):
    subprocess.run(['cmake', '-S', str(HERE), '-B', str(output),
                    '-DSDK_ROOT=' + str(source), '-DABI_LEGACY=' + ('ON' if legacy else 'OFF'),
                    '-DCMAKE_BUILD_TYPE=Release'], check=True)
    subprocess.run(['cmake', '--build', str(output), '--parallel', '4'], check=True)


def baseline_source(destination, fetch):
    if fetch:
        subprocess.run(['git', 'fetch', '--no-tags', '--depth=1', 'origin', BASELINE], cwd=ROOT, check=True)
    destination.mkdir()
    with tempfile.TemporaryFile() as archive:
        subprocess.run(['git', 'archive', BASELINE, 'core', 'aps', 'VERSION'], cwd=ROOT, stdout=archive, check=True)
        archive.seek(0)
        subprocess.run(['tar', '-xf', '-', '-C', str(destination)], stdin=archive, check=True)


class CaptureHandler(BaseHTTPRequestHandler):
    def capture(self):
        body = self.rfile.read(int(self.headers.get('Content-Length', 0)))
        self.server.wire.append((self.command, self.path, self.headers, body))
        response = b'{"RequestId":"fixture-response","Data":{"CustomerType":7},"Success":true}'
        self.send_response(200)
        self.send_header('Content-Type', 'application/json')
        self.send_header('Content-Length', str(len(response)))
        self.end_headers()
        self.wfile.write(response)

    do_GET = capture
    do_POST = capture

    def log_message(self, *_args):
        pass


def run(binary, mode):
    with HTTPServer(('127.0.0.1', 0), CaptureHandler) as server:
        server.wire = []
        thread = threading.Thread(target=server.serve_forever, kwargs={'poll_interval': 0.05})
        thread.start()
        try:
            output = subprocess.check_output(
                [str(binary), mode, '127.0.0.1:{}'.format(server.server_port)],
                text=True, timeout=20,
            ).strip()
        finally:
            server.shutdown()
            thread.join()
        return output, server.wire


def verify_legacy(wire):
    assert len(wire) == 2, wire
    for (method, path, headers, body), expected_method, action in zip(
            wire, ('GET', 'POST'), ('FixtureLegacy', 'GetFxCustomerType')):
        params = parse_qs(urlsplit(path).query)
        params.update(parse_qs(body.decode()))
        assert method == expected_method
        assert params['Action'] == [action]
        assert params['Signature'] and params['AccessKeyId'] == ['fixture-key']
        assert headers.get('Authorization') is None
        if action == 'GetFxCustomerType':
            assert params['Uid'] == ['123']


def verify_modern(wire):
    assert len(wire) == 2, wire
    for (method, path, headers, body), version in zip(wire, (3, 4)):
        assert (method, path, body) == ('POST', '/fixture', b'{"ok":true}')
        assert headers['x-acs-content-sha256'] == hashlib.sha256(body).hexdigest()
        assert headers['Authorization'].startswith('ACS{}-HMAC-SHA256 '.format(version))
        if version == 4:
            assert '/test-region-1/FixtureProduct/aliyun_v4_request' in headers['Authorization']


def sha256(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def class_exports(library):
    flags = ['-gU', '-C'] if sys.platform == 'darwin' else ['-D', '--defined-only', '-C']
    output = subprocess.check_output(['nm', *flags, str(library)], text=True)
    public_classes = re.compile(
        r'^(?:vtable for |typeinfo for |typeinfo name for |non-virtual thunk to )?AlibabaCloud::'
        r'(?:ClientConfiguration|ServiceRequest|CommonRequest|CommonClient|CoreClient|'
        r'RpcServiceClient|RpcServiceRequest|RoaServiceClient|RoaServiceRequest)(?:::|$)'
    )
    names = (line.split(maxsplit=2) for line in output.splitlines())
    return Counter(parts[2] for parts in names if len(parts) == 3 and public_classes.match(parts[2]))


def verify(directory, fetch):
    source = directory / 'baseline'
    baseline_source(source, fetch)
    old = directory / 'old-build'
    current = directory / 'new-build'
    build(source, old, legacy=True)
    build(ROOT, current, legacy=False)

    binary = old / 'abi_fixture'
    product = next(old.glob('libaps.*'))
    core = next(old.glob('libcore.*'))
    old_exports = class_exports(core)
    assert old_exports
    removed = old_exports - class_exports(current / core.name)
    assert not removed, removed
    unchanged = {path: sha256(path) for path in (binary, product)}
    old_sizes, before = run(binary, 'legacy')
    verify_legacy(before)

    shutil.copy2(core, directory / ('baseline-' + core.name))
    shutil.copy2(current / core.name, core)
    replaced_sizes, after = run(binary, 'legacy')
    verify_legacy(after)
    assert all(sha256(path) == digest for path, digest in unchanged.items())

    modern_sizes, modern = run(current / 'abi_fixture', 'modern')
    verify_modern(modern)
    assert old_sizes == replaced_sizes == modern_sizes, (old_sizes, replaced_sizes, modern_sizes)
    print('Object sizes (ClientConfiguration ServiceRequest CommonRequest CoreClient ApsClient):', old_sizes)
    print('Preserved V1 class exports:', sum(old_exports.values()))
    print('V1 prebuilt app and product SDK passed with both shared libraries; new caller passed V3 and V4.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--fetch-baseline', action='store_true', help='Fetch the published baseline in a shallow checkout.')
    parser.add_argument('--work-dir', type=Path, help='Keep both builds and the original shared library.')
    args = parser.parse_args()
    if args.work_dir:
        args.work_dir.mkdir(parents=True, exist_ok=False)
        verify(args.work_dir.resolve(), args.fetch_baseline)
    else:
        with tempfile.TemporaryDirectory(prefix='cpp-abi-') as temp:
            verify(Path(temp), args.fetch_baseline)
