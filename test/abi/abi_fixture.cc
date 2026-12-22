#include <alibabacloud/aps/ApsClient.h>
#include <alibabacloud/core/AlibabaCloud.h>
#include <alibabacloud/core/CommonClient.h>
#include <alibabacloud/core/CommonRequest.h>

#include <iostream>
#include <stdexcept>

using namespace AlibabaCloud;

namespace {

void verifyLegacy(const std::string &endpoint) {
  const Credentials credentials("fixture-key", "fixture-secret");
  ClientConfiguration config("cn-hangzhou");
  config.setEndpoint(endpoint);
  const ClientConfiguration copied(config);
  CommonClient common(credentials, copied);
  CommonRequest request;
  request.setDomain(endpoint);
  request.setScheme("http");
  request.setVersion("2023-01-01");
  request.setQueryParameter("Action", "FixtureLegacy");
  const CommonRequest copiedRequest(request);
  auto result = common.commonResponse(copiedRequest);
  if (!result.isSuccess() || result.result().payload().find("fixture-response") == std::string::npos)
    throw std::runtime_error("Legacy Common request failed");

  Aps::ApsClient generated(credentials, copied);
  Aps::Model::GetFxCustomerTypeRequest productRequest;
  productRequest.setScheme("http");
  productRequest.setUid(123);
  auto productResult = generated.getFxCustomerType(productRequest);
  if (!productResult.isSuccess() || productResult.result().requestId() != "fixture-response" ||
      productResult.result().getData().customerType != 7)
    throw std::runtime_error("Legacy prebuilt product SDK request failed");
}

#ifndef ABI_LEGACY
void verifyModern(const std::string &endpoint) {
  const Credentials credentials("fixture-key", "fixture-secret");
  ClientConfiguration config("test-region-1");
  config.setEndpointSuffix("example.test");
  config.setSignatureVersion(SignatureVersion::V3);
  const ClientConfiguration copied(config);
  CommonClient client(credentials, copied);

  CommonRequest request(CommonRequest::RoaPattern);
  request.setProduct("FixtureProduct");
  request.setDomain(endpoint);
  request.setScheme("http");
  request.setResourcePath("/fixture");
  request.setVersion("2023-01-01");
  request.setHttpMethod(HttpRequest::Post);
  request.setHeaderParameter("Content-Type", "application/json");
  const std::string body = "{\"ok\":true}";
  request.setContent(body.data(), body.size());

  auto v3 = client.commonResponse(request);
  if (!v3.isSuccess())
    throw std::runtime_error("New caller's inherited V3 request failed");

  request.setSysSignatureVersion(SignatureVersion::V4);
  CommonRequest copiedRequest(request);
  auto v4 = client.commonResponseCallable(copiedRequest).get();
  if (!v4.isSuccess())
    throw std::runtime_error("New caller's copied V4 request failed");
}
#endif

} // namespace

int main(int argc, char **argv) {
  if (argc != 3) return 2;
  std::cout << sizeof(ClientConfiguration) << ' ' << sizeof(ServiceRequest)
            << ' ' << sizeof(CommonRequest) << ' ' << sizeof(CoreClient)
            << ' ' << sizeof(Aps::ApsClient) << '\n';
  InitializeSdk();
  int status = 0;
  try {
#ifndef ABI_LEGACY
    if (std::string(argv[1]) == "modern")
      verifyModern(argv[2]);
    else
#endif
      verifyLegacy(argv[2]);
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    status = 1;
  }
  ShutdownSdk();
  return status;
}
