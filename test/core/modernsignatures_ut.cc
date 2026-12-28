#include <gtest/gtest.h>
#include <alibabacloud/core/AlibabaCloud.h>
#include <alibabacloud/core/CommonClient.h>
#include <alibabacloud/core/CommonRequest.h>
#include <alibabacloud/core/ModernSignatureComposer.h>
#include <alibabacloud/core/RpcServiceClient.h>
#include <alibabacloud/core/RoaServiceClient.h>
#include <alibabacloud/core/SimpleCredentialsProvider.h>
#include <alibabacloud/core/Utils.h>
#include "../../core/src/CurlHttpClient.h"
#include <fstream>
#include <iterator>
#include <new>
#include <stdexcept>

using namespace AlibabaCloud;
namespace {
class InspectCommon : public CommonClient {
public:
  using CommonClient::CommonClient;
  using CommonClient::buildHttpRequest;
};
class InspectRpc : public RpcServiceClient {
public:
  using RpcServiceClient::RpcServiceClient;
  using RpcServiceClient::buildHttpRequest;
};
class InspectRoa : public RoaServiceClient {
public:
  using RoaServiceClient::RoaServiceClient;
  using RoaServiceClient::buildHttpRequest;
};
class FixtureRpcRequest : public RpcServiceRequest {
public:
  FixtureRpcRequest() : RpcServiceRequest("FixtureProduct", "2023-01-01", "FixtureAction") { setParameter("Action", "FixtureAction"); }
  using ServiceRequest::setContent;
};
class FixtureRoaRequest : public RoaServiceRequest {
public:
  FixtureRoaRequest() : RoaServiceRequest("FixtureProduct", "2023-01-01") { setResourcePath("/api/fixtures"); setHeader("x-acs-action", "FixtureAction"); }
  using ServiceRequest::setContent;
};
HttpRequest::Method parseMethod(const std::string &name) {
  for (auto method : {HttpRequest::Get, HttpRequest::Post, HttpRequest::Put, HttpRequest::Delete})
    if (HttpMethodToString(method) == name) return method;
  throw std::invalid_argument("Unsupported fixture method");
}
std::string body(const HttpRequest &r) { return std::string(r.body() ? r.body() : "", r.bodySize()); }

TEST(ModernSignatures, IndependentJavaVerifiedVectors) {
  std::string filename(__FILE__);
  filename = filename.substr(0, filename.find_last_of("/\\")) + "/fixtures/modern-signatures.json";
  std::ifstream file(filename);
  ASSERT_TRUE(file.good());
  Json::Value vectors; Json::Reader reader;
  ASSERT_TRUE(reader.parse(file, vectors));
  for (const auto &v : vectors) {
    HttpRequest headers;
    for (const auto &name : v["headers"].getMemberNames()) headers.setHeader(name, v["headers"][name].asString());
    auto encoded = v["payload_base64"].asString();
    std::string payload;
    const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    unsigned int value = 0, bits = 0;
    for (char c : encoded) {
      if (c == '=') break;
      value = (value << 6) | static_cast<unsigned int>(alphabet.find(c)); bits += 6;
      if (bits >= 8) { bits -= 8; payload += static_cast<char>((value >> bits) & 255); }
    }
    for (auto version : {SignatureVersion::V3, SignatureVersion::V4}) {
      const auto &expected = v["expected"][version == SignatureVersion::V4 ? "v4" : "v3"];
      auto canonical = ModernSignatureComposer::canonicalRequest(parseMethod(v["method"].asString()), v["path"].asString(), expected["query"].asString(), headers.headers(), payload);
      EXPECT_EQ(expected["canonical"].asString(), canonical) << v["name"].asString();
      EXPECT_EQ(expected["authorization"].asString(), ModernSignatureComposer::authorization(version,
          Credentials(v["key_id"].asString(), v["secret"].asString()), v["date"].asString(), v["region"].asString(), v["product"].asString(), headers.headers(), canonical));
    }
  }
}

TEST(ModernSignatures, CommonRpcAndRoaPreservePayloadTokenAndScope) {
  for (auto version : {SignatureVersion::V3, SignatureVersion::V4}) {
    ClientConfiguration config("test-region-1"); config.setSignatureVersion(version); config.setEndpointSuffix("example.test");
    InspectCommon client(Credentials("fixture-key", "fixture-secret", "fixture-token"), config);
    for (auto pattern : {CommonRequest::RpcPattern, CommonRequest::RoaPattern}) {
      CommonRequest request(pattern); request.setProduct("FixtureProduct"); request.setVersion("2023-01-01");
      request.setResourcePath("/api/fixtures"); request.setQueryParameter("Action", "FixtureAction");
      request.setQueryParameter("a/b", "2"); request.setQueryParameter("a-b", "1");
      request.setHeaderParameter("Content-Type", "application/json");
      request.setHeaderParameter("X-Acs-Fixture", " first "); request.setHeaderParameter("x-acs-fixture", "second");
      std::string payload = "{\"text\":\"测试\"}"; request.setContent(payload.data(), payload.size());
      auto built = client.buildHttpRequest("fixture.test-region-1.example.test", request, HttpRequest::Post);
      EXPECT_EQ(payload, body(built)); EXPECT_EQ("application/json", built.header("content-type"));
      EXPECT_EQ(ComputeContentMD5(payload.data(), payload.size()), built.header("content-md5"));
      EXPECT_EQ("fixture-token", built.header("x-acs-security-token"));
      EXPECT_EQ("first,second", built.header("x-acs-fixture"));
      EXPECT_NE(std::string::npos, built.url().query().find("a%2Fb=2"));
      EXPECT_EQ(std::string::npos, built.url().query().find("Signature="));
      if (version == SignatureVersion::V4) EXPECT_NE(std::string::npos, built.header("authorization").find("/test-region-1/FixtureProduct/aliyun_v4_request"));
      request.setSignatureVersion(SignatureVersion::V1);
      auto legacy = client.buildHttpRequest("fixture.example.test", request, HttpRequest::Post);
      EXPECT_EQ(std::string::npos, legacy.header("authorization").find("ACS4"));
    }
  }
}

TEST(ModernSignatures, GeneratedRequestsAndBodyRegionUseTheSameBuilder) {
  for (auto version : {SignatureVersion::V3, SignatureVersion::V4}) {
    ClientConfiguration config("signing-region"); config.setSignatureVersion(version);
    auto credentials = std::make_shared<SimpleCredentialsProvider>("fixture-key", "fixture-secret");
    InspectRpc rpc("FixtureProduct", credentials, config);
    InspectRoa roa("FixtureProduct", credentials, config);
    FixtureRpcRequest request; request.setBodyParameter("RegionId", "business-region"); request.setBodyParameter("Text", "测试+ /");
    auto built = rpc.buildHttpRequest("fixture.example.test", request, HttpRequest::Post);
    EXPECT_NE(std::string::npos, body(built).find("RegionId=business-region"));
    EXPECT_EQ(std::string::npos, built.url().query().find("RegionId="));
    EXPECT_EQ("application/x-www-form-urlencoded", built.header("content-type"));
    FixtureRoaRequest rest; rest.setHeader("Content-Type", "application/octet-stream");
    const char bytes[] = {'\0', static_cast<char>(0xff), '\r', '\n'}; rest.setContent(bytes, sizeof(bytes));
    auto raw = roa.buildHttpRequest("fixture.example.test", rest, HttpRequest::Put);
    EXPECT_EQ(std::string(bytes, sizeof(bytes)), body(raw));
    EXPECT_EQ("FixtureAction", raw.header("x-acs-action"));
  }
}

TEST(ModernSignatures, CopyAndMovePreserveAsyncRequestConfigurationAndBody) {
  CommonRequest original; original.setProduct("FixtureProduct"); original.setVersion("2023-01-01"); original.setSignatureVersion(SignatureVersion::V4); original.setEndpointSuffix("example.test");
  original.setMethod(HttpRequest::Post); original.setBodyParameter("text", "fixture"); original.setHeader("x-acs-fixture", "first");
  std::string payload = "{\"name\":\"fixture\"}"; original.setContent(payload.data(), payload.size());
  CommonRequest copied(original), assigned; assigned = original;
  CommonRequest moved(std::move(copied)), moveAssigned; moveAssigned = std::move(assigned);
  for (const auto *r : {&original, &moved, &moveAssigned}) {
    EXPECT_EQ(SignatureVersion::V4, r->signatureVersion()); EXPECT_EQ("example.test", r->endpointSuffix());
    EXPECT_EQ(HttpRequest::Post, r->method()); EXPECT_EQ(original.bodyParameters(), r->bodyParameters()); EXPECT_EQ(original.headers(), r->headers());
    EXPECT_EQ(payload, std::string(r->content(), r->contentSize()));
  }
}

TEST(ModernSignatures, SignatureOptionsFollowObjectLifetime) {
  alignas(ClientConfiguration) unsigned char configStorage[sizeof(ClientConfiguration)];
  auto *config = new (configStorage) ClientConfiguration("test-region-1");
  config->setSignatureVersion(SignatureVersion::V4);
  config->setEndpointSuffix("example.test");
  ClientConfiguration copied(*config), assigned;
  assigned = std::move(copied); // ClientConfiguration has value-copy semantics for rvalues.
  EXPECT_EQ(SignatureVersion::V4, assigned.signatureVersion());
  EXPECT_EQ("example.test", assigned.endpointSuffix());
  config->~ClientConfiguration();
  config = new (configStorage) ClientConfiguration;
  EXPECT_EQ(SignatureVersion::V1, config->signatureVersion());
  EXPECT_TRUE(config->endpointSuffix().empty());
  assigned = *config;
  EXPECT_EQ(SignatureVersion::V1, assigned.signatureVersion());
  EXPECT_TRUE(assigned.endpointSuffix().empty());
  config->~ClientConfiguration();

  struct Request : ServiceRequest {
    Request() : ServiceRequest("FixtureProduct", "2023-01-01") {}
  };
  alignas(Request) unsigned char requestStorage[sizeof(Request)];
  auto *request = new (requestStorage) Request;
  request->setSignatureVersion(SignatureVersion::V3);
  request->setEndpointSuffix("example.test");
  Request moved(std::move(*request)), moveAssigned;
  moveAssigned = std::move(moved);
  EXPECT_EQ(SignatureVersion::V3, moveAssigned.signatureVersion());
  EXPECT_EQ("example.test", moveAssigned.endpointSuffix());
  EXPECT_EQ(SignatureVersion::Default, request->signatureVersion());
  EXPECT_EQ(SignatureVersion::Default, moved.signatureVersion());
  request->setSignatureVersion(SignatureVersion::V4);
  request->~Request();
  request = new (requestStorage) Request;
  EXPECT_EQ(SignatureVersion::Default, request->signatureVersion());
  EXPECT_TRUE(request->endpointSuffix().empty());
  *request = moveAssigned;
  EXPECT_EQ(SignatureVersion::V3, request->signatureVersion());
  EXPECT_EQ("example.test", request->endpointSuffix());
  request->~Request();
}

class BusinessSignatureRequest : public FixtureRpcRequest {
public:
  void setSignatureVersion(const std::string &value) { setParameter("SignatureVersion", value); }
  std::string getSignatureVersion() const { return parameter("SignatureVersion"); }
};
TEST(ModernSignatures, SystemVersionDoesNotHideTheBusinessSetter) {
  ClientConfiguration config("test-region-1");
  auto credentials = std::make_shared<SimpleCredentialsProvider>("fixture-key", "fixture-secret");
  InspectRpc client("FixtureProduct", credentials, config);
  BusinessSignatureRequest request; request.setSignatureVersion("callback-choice");
  request.setSysSignatureVersion(SignatureVersion::V4);
  auto built = client.buildHttpRequest("fixture.example.test", request, HttpRequest::Get);
  EXPECT_EQ("callback-choice", request.getSignatureVersion());
  EXPECT_NE(std::string::npos, built.url().query().find("SignatureVersion=callback-choice"));
  EXPECT_EQ(0, built.header("authorization").find("ACS4-HMAC-SHA256"));
}

TEST(ModernSignatures, XmlResponseFormatIsPreserved) {
  ClientConfiguration config("test-region-1"); config.setSignatureVersion(SignatureVersion::V4);
  InspectCommon client(Credentials("fixture-key", "fixture-secret"), config);
  CommonRequest request; request.setProduct("FixtureProduct"); request.setVersion("2023-01-01");
  request.setQueryParameter("Format", "XML");
  auto built = client.buildHttpRequest("fixture.example.test", request, HttpRequest::Get);
  EXPECT_EQ("application/xml", built.header("accept"));
}

TEST(ModernSignatures, ScopeInferenceDefaultsAndMissingProduct) {
  ClientConfiguration config;
  EXPECT_EQ(SignatureVersion::V1, config.signatureVersion());
  CommonRequest request; EXPECT_EQ(SignatureVersion::Default, request.signatureVersion());
  EXPECT_EQ("test-region-1", ModernSignatureComposer::region("fixture.test-region-1.example.test", "", " EXAMPLE.TEST "));
  EXPECT_EQ("override", ModernSignatureComposer::region("fixture.example.test", "override", ""));
  EXPECT_EQ("center", ModernSignatureComposer::region("unknown.example.invalid", "", "example.test"));
  config.setSignatureVersion(SignatureVersion::V4);
  InspectCommon client(Credentials("fixture-key", "fixture-secret"), config);
  EXPECT_THROW(client.buildHttpRequest("fixture.example.test", request, HttpRequest::Get), std::invalid_argument);
}
TEST(ModernSignatures, BinaryPayloadIsNotTruncatedByTheHttpTransport) {
  for (auto version : {SignatureVersion::V3, SignatureVersion::V4}) {
    ClientConfiguration config("test-region-1"); config.setSignatureVersion(version);
    CommonClient client(Credentials("fixture-key", "fixture-secret"), config);
    for (auto method : {HttpRequest::Post, HttpRequest::Put, HttpRequest::Delete, HttpRequest::Patch}) {
      CommonRequest request; request.setProduct("FixtureProduct"); request.setVersion("2023-01-01");
      request.setDomain("127.0.0.1:8021"); request.setScheme("http"); request.setResourcePath("/signature-payload-fixture");
      request.setHttpMethod(method); request.setHeaderParameter("Content-Type", "application/octet-stream");
      const char bytes[] = {'\0', static_cast<char>(0xff), '\r', '\n'}; request.setContent(bytes, sizeof(bytes));
      auto outcome = client.commonResponse(request); ASSERT_TRUE(outcome.isSuccess());
      Json::Value response; Json::Reader reader; ASSERT_TRUE(reader.parse(outcome.result().payload(), response));
      EXPECT_EQ(HttpMethodToString(method), response["method"].asString());
      EXPECT_EQ(4, response["size"].asInt()); EXPECT_TRUE(response["sha256Matches"].asBool()); EXPECT_TRUE(response["md5Matches"].asBool());
    }
  }
}

TEST(ModernSignatures, SignedHeadersMatchEmptyAndNonemptyHeadersOnTheWire) {
  for (auto version : {SignatureVersion::V3, SignatureVersion::V4}) {
    ClientConfiguration config("test-region-1");
    config.setSignatureVersion(version);
    CommonClient client(Credentials("fixture-key", "fixture-secret"), config);
    CommonRequest request(CommonRequest::RoaPattern);
    request.setProduct("FixtureProduct");
    request.setVersion("2023-01-01");
    request.setScheme("http");
    request.setDomain("127.0.0.1:8021");
    request.setResourcePath("/signature-payload-fixture");
    for (const auto value : {"", "  ", "present"}) {
      request.setHeaderParameter("X-Acs-Fixture", value);
      auto outcome = client.commonResponse(request);
      ASSERT_TRUE(outcome.isSuccess());
      Json::Value capture;
      Json::Reader reader;
      ASSERT_TRUE(reader.parse(outcome.result().payload(), capture));
      ASSERT_TRUE(capture["missingSignedHeaders"].isArray());
      EXPECT_EQ(0u, capture["missingSignedHeaders"].size());
      const bool present = std::string(value) == "present";
      EXPECT_EQ(present, capture["fixtureSigned"].asBool());
      EXPECT_EQ(present, capture.isMember("fixtureValue"));
      if (present)
        EXPECT_EQ(value, capture["fixtureValue"].asString());
    }
  }
}

TEST(ModernSignatures, EmptyPostAndDeleteSignTheTransportContentType) {
  for (auto version : {SignatureVersion::V3, SignatureVersion::V4}) {
    ClientConfiguration config("test-region-1"); config.setSignatureVersion(version);
    CommonClient client(Credentials("fixture-key", "fixture-secret"), config);
    for (auto method : {HttpRequest::Post, HttpRequest::Delete}) {
      CommonRequest request; request.setProduct("FixtureProduct"); request.setVersion("2023-01-01");
      request.setDomain("127.0.0.1:8021"); request.setScheme("http"); request.setResourcePath("/signature-payload-fixture");
      request.setHttpMethod(method);
      auto outcome = client.commonResponse(request); ASSERT_TRUE(outcome.isSuccess());
      Json::Value response; Json::Reader reader; ASSERT_TRUE(reader.parse(outcome.result().payload(), response));
      EXPECT_EQ(HttpMethodToString(method), response["method"].asString());
      EXPECT_EQ(0, response["size"].asInt()); EXPECT_TRUE(response["sha256Matches"].asBool());
      EXPECT_EQ("application/x-www-form-urlencoded", response["contentType"].asString());
      EXPECT_TRUE(response["contentTypeSigned"].asBool());
    }
  }
}

TEST(ModernSignatures, RoaRequestSignsTheSamePathThatLibcurlSends) {
  const Credentials credentials("fixture-key", "fixture-secret");
  const std::string endpoint = "127.0.0.1:8021", payload = "{\"name\":\"fixture\"}";
  struct PathFixture {
    const char *input;
    const char *expected;
  };
  const PathFixture paths[] = {
      {"/signature-path-fixture/./item", "/signature-path-fixture/item"},
      {"/signature-path-fixture/old/../part%2Fchild", "/signature-path-fixture/part%2Fchild"},
      {"/signature-path-fixture//item/.", "/signature-path-fixture//item/"},
      {"/signature-path-fixture/item/..", "/signature-path-fixture/"},
  };
  CurlHttpClient transport;
  for (auto version : {SignatureVersion::V3, SignatureVersion::V4}) {
    ClientConfiguration config("test-region-1");
    config.setSignatureVersion(version);
    InspectCommon client(credentials, config);
    for (const auto &path : paths) {
      SCOPED_TRACE(path.input);
      CommonRequest request(CommonRequest::RoaPattern);
      request.setProduct("FixtureProduct");
      request.setVersion("2023-01-01");
      request.setScheme("http");
      request.setResourcePath(path.input);
      request.setQueryParameter("Filter", "one/two");
      request.setHeaderParameter("Content-Type", "application/json");
      request.setContent(payload.data(), payload.size());
      const auto built = client.buildHttpRequest(endpoint, request, HttpRequest::Post);
      const auto outcome = transport.makeRequest(built);
      ASSERT_TRUE(outcome.isSuccess());
      const auto response = outcome.result();
      Json::Value capture;
      Json::Reader reader;
      ASSERT_TRUE(reader.parse(std::string(response.body(), response.bodySize()), capture));
      ASSERT_TRUE(capture["sha256Matches"].asBool());
      const auto target = capture["target"].asString();
      ASSERT_EQ(std::string(path.expected) + "?Filter=one%2Ftwo", target);
      const auto queryStart = target.find('?');
      const auto headers = built.headers();
      const auto canonical = ModernSignatureComposer::canonicalRequest(HttpRequest::Post,
          target.substr(0, queryStart), target.substr(queryStart + 1), headers, payload);
      const auto date = built.header("x-acs-date");
      const auto shortDate = date.substr(0, 4) + date.substr(5, 2) + date.substr(8, 2);
      EXPECT_EQ(ModernSignatureComposer::authorization(version, credentials, shortDate,
          "test-region-1", "FixtureProduct", headers, canonical), built.header("authorization"));
    }
  }
}

}
