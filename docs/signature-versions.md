# Optional signature V3 and V4

`ClientConfiguration` defaults to `SignatureVersion::V1`, preserving the existing RPC/ROA signing protocol and legacy signer objects.

```cpp
#include <alibabacloud/core/CommonClient.h>
#include <alibabacloud/core/CommonRequest.h>

AlibabaCloud::ClientConfiguration configuration("cn-hangzhou");
configuration.setSignatureVersion(AlibabaCloud::SignatureVersion::V4); // or V3
AlibabaCloud::CommonClient client(existingCredentials, configuration);

AlibabaCloud::CommonRequest request;
request.setProduct("Ecs"); // V4 requires the original case-sensitive product code
request.setVersion("2014-05-26");
request.setQueryParameter("Action", "DescribeRegions");
request.setDomain("ecs.cn-hangzhou.aliyuncs.com");
request.setSignatureVersion(AlibabaCloud::SignatureVersion::V3); // optional override

configuration.setEndpointSuffix("example.test"); // configure before constructing a client
// request.setEndpointSuffix("example.test") overrides the client suffix.
```

For generated models with a business `setSignatureVersion(string)` method, select the signing protocol with `request.setSysSignatureVersion(SignatureVersion::V4)` instead. The business setter remains unchanged.

Generated product clients use the same `ClientConfiguration` switch. A request's default `SignatureVersion::Default` inherits the client setting; an explicit request version overrides it. Set a raw body with `setContent(data, size)` on Common requests, or use the product request's existing body setters. Signature options, headers and payloads survive request copying for asynchronous/callable requests. libcurl uses explicit byte lengths for binary payloads, including embedded NUL bytes.

The ABI regression in `test/abi/verify.py` builds a legacy application and generated product SDK with the baseline headers and shared library. It repeats their V1 calls after replacing just the Core library, then runs a new caller with both V3 and V4.

Both versions use HMAC-SHA256. V4 derives a signing key for the UTC date, signing region and **case-sensitive product code**. Explicitly selecting a version does not enable automatic fallback. The existing default RPC/ROA protocol and existing legacy signer configuration remain unchanged.

The request setting takes precedence over the client setting. V4 uses the configured region when present; otherwise it infers the region from the endpoint and uses `center` when the endpoint has no regional component. `EndpointSuffix` only supplies the suffix for signing-region inference; it does not change endpoint resolution. Unset or blank suffix settings fall back to `ALIBABA_CLOUD_ENDPOINT_SUFFIX`, then `aliyuncs.com` (the public `aliyuncs.alibaba` suffix is also recognized). Use only the suffix appropriate for your environment.

RPC and ROA requests sign the exact serialized payload. Query parameters stay in the query and body parameters stay in the body. For raw JSON or binary content, set the content type and body before sending. STS credentials continue to use the existing credential provider; temporary credentials are carried in signed headers for V3/V4.

The tests include independent canonical-request and Authorization vectors verified against the Java V1 implementation, special-character query ordering, UTF-8 and binary payloads, legacy defaults and credential handling. Test domains and credentials are fictional.
