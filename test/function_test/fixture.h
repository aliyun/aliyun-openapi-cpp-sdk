#pragma once

#include <alibabacloud/core/CoreClient.h>
#include <alibabacloud/core/RoaServiceClient.h>
#include <alibabacloud/core/RpcServiceClient.h>
#include <alibabacloud/core/SimpleCredentialsProvider.h>
#include <gtest/gtest.h>

namespace {
const std::string key = "fixture-id";
const std::string secret = "fixture-secret";

AlibabaCloud::ClientConfiguration fixtureConfig() {
  AlibabaCloud::ClientConfiguration config("cn-hangzhou");
  config.setEndpoint("fixture.invalid");
  return config;
}

// Intercept transport after request construction. Exercise the production
// signer, error parser and generated models without contacting product APIs.
template <typename Base> class FixtureClient : public Base {
public:
  using Base::Base;
  std::string action, path, body, query, payload;
  int status = 200;
  long connect = 0, read = 0;

protected:
  AlibabaCloud::HttpClient::HttpResponseOutcome
  AttemptRequest(const std::string &endpoint,
                 const AlibabaCloud::ServiceRequest &request,
                 AlibabaCloud::HttpRequest::Method method) const override {
    using namespace AlibabaCloud;
    auto sent = this->buildHttpRequest(endpoint, request, method);
    const auto params = sent.url().query();
    if (!action.empty()) {
      EXPECT_NE(std::string::npos, params.find("Action=" + action));
      EXPECT_NE(std::string::npos, params.find("Signature="));
    } else {
      EXPECT_FALSE(path.empty());
      EXPECT_EQ(path, sent.url().path());
      EXPECT_FALSE(sent.header("Authorization").empty());
    }
    if (!query.empty())
      EXPECT_NE(std::string::npos, params.find(query));
    if (!body.empty()) {
      EXPECT_EQ(HttpRequest::Post, sent.method());
      EXPECT_EQ(body, std::string(sent.body(), sent.bodySize()));
    }
    if (connect) {
      EXPECT_EQ(connect, sent.connectTimeout());
      EXPECT_EQ(read, sent.readTimeout());
      return HttpClient::HttpResponseOutcome(
          Error("OperationTimeoutError", "fixture transport timeout"));
    }
    HttpResponse response(sent);
    response.setStatusCode(status);
    response.setBody(payload.data(), payload.size());
    if (this->hasResponseError(response))
      return HttpClient::HttpResponseOutcome(this->buildCoreError(response));
    return HttpClient::HttpResponseOutcome(response);
  }
};

template <typename Base> class ProductFixture : public FixtureClient<Base> {
public:
  ProductFixture(const std::string &product,
                 const AlibabaCloud::ClientConfiguration &config = fixtureConfig())
      : FixtureClient<Base>(product,
            std::make_shared<AlibabaCloud::SimpleCredentialsProvider>(key, secret),
            config) {}

  template <typename Request>
  typename Base::JsonOutcome send(const Request &request) {
    return this->makeRequest("fixture.invalid", request);
  }
};
using RpcFixture = ProductFixture<AlibabaCloud::RpcServiceClient>;
using RoaFixture = ProductFixture<AlibabaCloud::RoaServiceClient>;
} // namespace
