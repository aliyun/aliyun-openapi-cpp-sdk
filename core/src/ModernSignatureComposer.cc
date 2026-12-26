#include <alibabacloud/core/ModernSignatureComposer.h>
#include <alibabacloud/core/Utils.h>
#include <alibabacloud/core/AlibabaCloud.h>
#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#else
#include <openssl/hmac.h>
#include <openssl/sha.h>
#endif
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace AlibabaCloud {
namespace {
std::string hex(const unsigned char *data, size_t size) {
  const char *digits = "0123456789abcdef";
  std::string result;
  for (size_t i = 0; i < size; ++i) { result += digits[data[i] >> 4]; result += digits[data[i] & 15]; }
  return result;
}
#ifdef _WIN32
// CNG is supplied by Windows; V3/V4 do not add an OpenSSL dependency there.
std::string cngDigest(const std::string &value, const std::string *key) {
  struct Algorithm {
    BCRYPT_ALG_HANDLE handle = nullptr;
    ~Algorithm() { if (handle) BCryptCloseAlgorithmProvider(handle, 0); }
  } algorithm;
  struct Hash {
    BCRYPT_HASH_HANDLE handle = nullptr;
    ~Hash() { if (handle) BCryptDestroyHash(handle); }
  };
  auto check = [](NTSTATUS status) { if (status < 0) throw std::runtime_error("Unable to calculate SHA256 with Windows CNG"); };
  check(BCryptOpenAlgorithmProvider(&algorithm.handle, BCRYPT_SHA256_ALGORITHM, nullptr, key ? BCRYPT_ALG_HANDLE_HMAC_FLAG : 0));
  DWORD objectSize = 0, written = 0;
  check(BCryptGetProperty(algorithm.handle, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&objectSize), sizeof(objectSize), &written, 0));
  std::vector<unsigned char> object(objectSize), result(32);
  Hash digest; // Destroy the CNG hash before releasing its backing object buffer.
  check(BCryptCreateHash(algorithm.handle, &digest.handle, object.data(), objectSize,
      key ? reinterpret_cast<PUCHAR>(const_cast<char *>(key->data())) : nullptr, key ? static_cast<ULONG>(key->size()) : 0, 0));
  check(BCryptHashData(digest.handle, reinterpret_cast<PUCHAR>(const_cast<char *>(value.data())), static_cast<ULONG>(value.size()), 0));
  check(BCryptFinishHash(digest.handle, result.data(), static_cast<ULONG>(result.size()), 0));
  return std::string(reinterpret_cast<char *>(result.data()), result.size());
}
#endif
std::string hash(const std::string &value) {
#ifdef _WIN32
  auto result = cngDigest(value, nullptr);
  return hex(reinterpret_cast<const unsigned char *>(result.data()), result.size());
#else
  unsigned char digest[SHA256_DIGEST_LENGTH];
  SHA256(reinterpret_cast<const unsigned char *>(value.data()), value.size(), digest);
  return hex(digest, sizeof(digest));
#endif
}
std::string hmac(const std::string &key, const std::string &value) {
#ifdef _WIN32
  return cngDigest(value, &key);
#else
  unsigned char result[EVP_MAX_MD_SIZE]; unsigned int size;
  if (!HMAC(EVP_sha256(), key.data(), static_cast<int>(key.size()),
      reinterpret_cast<const unsigned char *>(value.data()), value.size(), result, &size))
    throw std::runtime_error("Unable to calculate HMAC-SHA256");
  return std::string(reinterpret_cast<char *>(result), size);
#endif
}
std::string lower(std::string value) {
  std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) { return std::tolower(c); });
  return value;
}
std::string trim(const std::string &value) {
  auto start = value.find_first_not_of(" \t\r\n");
  return start == std::string::npos ? "" : value.substr(start, value.find_last_not_of(" \t\r\n") - start + 1);
}
bool signedHeader(const std::string &name) { return name == "host" || name == "content-type" || name.find("x-acs-") == 0; }
std::string signedHeaders(const HttpRequest::HeaderCollection &headers) {
  std::string names;
  for (const auto &h : headers) if (signedHeader(lower(h.first))) { if (!names.empty()) names += ";"; names += lower(h.first); }
  return names;
}
std::string encodePath(const std::string &path) {
  const char *hex = "0123456789ABCDEF";
  std::string result;
  for (size_t i = 0; i < path.size(); ++i) {
    unsigned char c = path[i];
    if (c == '/' || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') result += c;
    else if (c == '%' && i + 2 < path.size() && std::isxdigit(static_cast<unsigned char>(path[i + 1])) && std::isxdigit(static_cast<unsigned char>(path[i + 2]))) {
      result += path.substr(i, 3); i += 2;
    } else { result += '%'; result += hex[c >> 4]; result += hex[c & 15]; }
  }
  return result;
}
std::string normalizePath(const std::string &path) {
  // Match libcurl's removal of literal dot segments before signing the URL.
  // Keep empty segments and escapes such as %2F as part of the request path.
  std::vector<std::string> segments;
  size_t start = !path.empty() && path.front() == '/' ? 1 : 0;
  for (;;) {
    const auto end = path.find('/', start);
    const auto segment = path.substr(start, end - start);
    if (segment == "." || segment == "..") {
      if (segment == ".." && !segments.empty())
        segments.pop_back();
      if (end == std::string::npos)
        segments.emplace_back();
    } else {
      segments.push_back(segment);
    }
    if (end == std::string::npos)
      break;
    start = end + 1;
  }
  std::string normalized;
  for (const auto &segment : segments)
    normalized += "/" + segment;
  return normalized;
}
std::string queryString(const ServiceRequest::ParameterCollection &query, SignatureVersion version) {
  std::vector<std::pair<std::string, std::string>> encoded;
  for (const auto &p : query) encoded.emplace_back(UrlEncode(p.first), UrlEncode(p.second));
  if (version == SignatureVersion::V4) std::sort(encoded.begin(), encoded.end());
  std::string result;
  for (const auto &p : encoded) { if (!result.empty()) result += "&"; result += p.first + "=" + p.second; }
  return result;
}
}
SignatureVersion ModernSignatureComposer::version(const ServiceRequest &msg, const ClientConfiguration &config) {
  return msg.signatureVersion() == SignatureVersion::Default ? config.signatureVersion() : msg.signatureVersion();
}
std::string ModernSignatureComposer::region(const std::string &endpoint, const std::string &regionId, const std::string &configured) {
  if (!regionId.empty()) return regionId;
  const char *environment = std::getenv("ALIBABA_CLOUD_ENDPOINT_SUFFIX");
  std::string suffix = trim(configured);
  if (suffix.empty() && environment) suffix = trim(environment);
  suffix = suffix.empty() ? "aliyuncs.com" : lower(suffix);
  auto host = endpoint.substr(0, endpoint.find(':'));
  for (const auto &domain : {suffix, std::string("aliyuncs.com"), std::string("aliyuncs.alibaba")}) {
    auto end = "." + domain;
    if (host.size() > end.size() && host.compare(host.size() - end.size(), end.size(), end) == 0) {
      host.erase(host.size() - end.size()); break;
    }
  }
  auto dot = host.find('.');
  return dot != std::string::npos && host.find('.', dot + 1) == std::string::npos ? host.substr(dot + 1) : "center";
}
std::string ModernSignatureComposer::canonicalRequest(HttpRequest::Method method, const std::string &path,
    const std::string &query, const HttpRequest::HeaderCollection &headers, const std::string &payload) {
  std::string result = HttpMethodToString(method) + "\n" + (path.empty() ? "/" : path) + "\n" + query + "\n";
  for (const auto &h : headers) if (signedHeader(lower(h.first))) result += lower(h.first) + ":" + trim(h.second) + "\n";
  return result + "\n" + signedHeaders(headers) + "\n" + hash(payload);
}
std::string ModernSignatureComposer::authorization(SignatureVersion version, const Credentials &credentials,
    const std::string &date, const std::string &regionId, const std::string &product,
    const HttpRequest::HeaderCollection &headers, const std::string &canonical) {
  std::string algorithm = version == SignatureVersion::V4 ? "ACS4-HMAC-SHA256" : "ACS3-HMAC-SHA256";
  std::string key = credentials.accessKeySecret(), scope;
  if (version == SignatureVersion::V4) {
    key = "aliyun_v4" + key;
    for (const auto &part : {date, regionId, product, std::string("aliyun_v4_request")}) key = hmac(key, part);
    scope = "/" + date + "/" + regionId + "/" + product + "/aliyun_v4_request";
  }
  auto raw = hmac(key, algorithm + "\n" + hash(canonical));
  auto signature = hex(reinterpret_cast<const unsigned char *>(raw.data()), raw.size());
  auto auth = algorithm + " Credential=" + credentials.accessKeyId() + scope;
  return version == SignatureVersion::V4 ? auth + ",SignedHeaders=" + signedHeaders(headers) + ",Signature=" + signature
      : auth + ",Signature=" + signature + ",SignedHeaders=" + signedHeaders(headers);
}
HttpRequest ModernSignatureComposer::build(const std::string &endpoint, const ServiceRequest &msg,
    HttpRequest::Method method, const Credentials &credentials, const ClientConfiguration &config, bool rpc,
    ServiceRequest::ParameterCollection query, ServiceRequest::ParameterCollection inputHeaders) {
  auto selected = version(msg, config);
  if (selected != SignatureVersion::V3 && selected != SignatureVersion::V4)
    throw std::invalid_argument("Expected signature V3 or V4");
  if (selected == SignatureVersion::V4 && msg.product().empty())
    throw std::invalid_argument("Signature V4 requires the request product code");
  Url url;
  url.setScheme(msg.scheme().empty() ? "https" : msg.scheme());
  url.setHost(endpoint);
  url.setPath(normalizePath(encodePath(msg.resourcePath())));
  auto bodyParams = msg.bodyParameters();
  if (rpc && !config.regionId().empty() && !query.count("RegionId") && !bodyParams.count("RegionId")) query["RegionId"] = config.regionId();
  auto encodedQuery = queryString(query, selected);
  url.setQuery(encodedQuery);
  HttpRequest request(url);
  request.setMethod(method);
  request.setConnectTimeout(msg.connectTimeout() == kInvalidTimeout ? config.connectTimeout() : msg.connectTimeout());
  request.setReadTimeout(msg.readTimeout() == kInvalidTimeout ? config.readTimeout() : msg.readTimeout());
  std::map<std::string, std::string> normalized;
  for (const auto &h : inputHeaders) {
    auto name = lower(h.first);
    normalized[name] = normalized.count(name) ? normalized[name] + "," + trim(h.second) : trim(h.second);
  }
  for (const auto &h : normalized) request.setHeader(h.first, h.second);
  if (request.header("accept").empty()) {
    auto accept = query.find("Accept"), format = query.find("Format");
    request.setHeader("accept", !rpc && accept != query.end() ? accept->second :
        (format != query.end() && format->second == "XML" ? "application/xml" : "application/json"));
  }
  request.removeHeader("authorization");
  request.removeHeader("x-acs-content-sm3");
  std::string body;
  if (method != HttpRequest::Method::Get && method != HttpRequest::Method::Head) {
    if (!bodyParams.empty()) {
      body = queryString(bodyParams, SignatureVersion::V4);
      request.setHeader("content-type", "application/x-www-form-urlencoded");
    } else if (msg.hasContent()) {
      body.assign(msg.content(), msg.contentSize());
      if (request.header("content-type").empty()) request.setHeader("content-type", "application/octet-stream");
    }
  }
  // libcurl adds this header for POSTFIELDS, including an empty POST/DELETE.
  // Materialize it before signing so V4 never sends an unsigned content-type.
  if ((method == HttpRequest::Post || method == HttpRequest::Delete) && request.header("content-type").empty())
    request.setHeader("content-type", "application/x-www-form-urlencoded");
  request.setBody(body.data(), body.size());
  if (!body.empty()) request.setHeader("content-md5", ComputeContentMD5(body.data(), body.size()));
  request.setHeader("host", endpoint);
  std::time_t t = std::time(nullptr);
  std::tm utc;
#ifdef _WIN32
  gmtime_s(&utc, &t);
#else
  gmtime_r(&t, &utc);
#endif
  char date[21];
  std::strftime(date, sizeof(date), "%Y-%m-%dT%H:%M:%SZ", &utc);
  request.setHeader("x-acs-date", date);
  request.setHeader("x-acs-signature-nonce", GenerateUuid());
  request.setHeader("x-acs-version", msg.version());
  auto action = query.find("Action");
  if (action != query.end()) request.setHeader("x-acs-action", action->second);
  request.setHeader("x-acs-content-sha256", hash(body));
  request.setHeader("x-sdk-client", std::string("CPP/") + ALIBABACLOUD_VERSION_STR);
  if (!credentials.sessionToken().empty()) {
    request.setHeader("x-acs-security-token", credentials.sessionToken());
    request.setHeader("x-acs-accesskey-id", credentials.accessKeyId());
  }
  // CurlHttpClient emits "Name: " for an empty value, which libcurl
  // interprets as removing that header. Keep SignedHeaders in sync.
  for (const auto &header : request.headers()) {
    if (header.second.empty() && signedHeader(lower(header.first)))
      request.removeHeader(header.first);
  }
  auto canonical = canonicalRequest(method, url.path(), encodedQuery, request.headers(), body);
  std::string shortDate(date); shortDate = shortDate.substr(0, 10); shortDate.erase(std::remove(shortDate.begin(), shortDate.end(), '-'), shortDate.end());
  request.setHeader("Authorization", authorization(selected, credentials, shortDate,
      region(endpoint, config.regionId(), msg.endpointSuffix().empty() ? config.endpointSuffix() : msg.endpointSuffix()),
      msg.product(), request.headers(), canonical));
  return request;
}
}
