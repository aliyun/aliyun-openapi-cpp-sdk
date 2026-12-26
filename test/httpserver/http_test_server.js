'use strict';
const express = require('express');
const bodyParser = require('body-parser');
const app = express();

app.listen(8021);

// Capture raw bytes before body parsers so binary signing is tested over real HTTP.
app.all(['/signature-payload-fixture', '/signature-path-fixture/*'], function (req, res) {
  const chunks = [];
  req.on('data', chunk => chunks.push(chunk));
  req.on('end', function () {
    const crypto = require('crypto');
    const bytes = Buffer.concat(chunks);
    const fields = (req.headers.authorization || '').split(',');
    const signed = fields.map(field => field.trim()).find(field => field.startsWith('SignedHeaders='));
    const names = signed ? signed.slice('SignedHeaders='.length).split(';') : [];
    res.json({
      target: req.originalUrl,
      method: req.method,
      size: bytes.length,
      contentType: req.headers['content-type'],
      contentTypeSigned: names.includes('content-type'),
      missingSignedHeaders: names.filter(name => !Object.prototype.hasOwnProperty.call(req.headers, name)),
      fixtureSigned: names.includes('x-acs-fixture'),
      fixtureValue: req.headers['x-acs-fixture'],
      sha256Matches: crypto.createHash('sha256').update(bytes).digest('hex') === req.headers['x-acs-content-sha256'],
      md5Matches: crypto.createHash('md5').update(bytes).digest('base64') === req.headers['content-md5']
    });
  });
});

app.use(bodyParser.urlencoded({ extended: false }));
app.use(bodyParser.text({ type: 'text/html' }))
app.use(bodyParser.raw({ type: 'application/vnd.custom-type' }))
app.use(bodyParser.json({ type: 'application/*+json' }))

app.get('*', function (req, res) {
  console.log('GET req.params: ', req.params);
  console.log('GET req.query:  ', req.query);
  if (req.params[0] === '/readTimeoutTest') {
    setTimeout(function() {
      res.send("something");
    }, Number(req.query.timeout) + 100);
  } else {
    res.send(JSON.stringify(req.query));
  }
});

app.post('*', function (req, res) {
  console.log('POST req.params: ', req.params);
  console.log('POST req.query:  ', req.query);
  console.log('POST req.body:', req.body);
  res.send('POST: ' + req.body);
});


app.put('*', function (req, res) {
  console.log('PUT req.params: ', req.params);
  console.log('PUT req.query:  ', req.query);
  console.log('PUT req.body:   ', req.body);
  res.send('PUT: ' + req.body);
});

app.delete('*', function(req, res) {
  console.log('DELETE req.params: ', req.params);
  console.log('DELETE req.query:  ', req.query);
  console.log('DELETE req.body:   ', req.body);
  res.send("DELETE: " + req.body);
});
