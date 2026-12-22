#include <alibabacloud/core/AlibabaCloud.h>
#include <alibabacloud/core/sts/StsClient.h>
#include <alibabacloud/core/CommonClient.h>
#include <alibabacloud/core/SimpleCredentialsProvider.h>
#include <alibabacloud/core/location/LocationClient.h>
#include <alibabacloud/ecs/model/DescribeInstancesRequest.h>
#include <alibabacloud/ecs/model/DescribeInstancesResult.h>
#include <alibabacloud/rds/model/DescribeRegionsRequest.h>
#include <alibabacloud/rds/model/DescribeRegionsResult.h>
#include <alibabacloud/vpc/model/DescribeAccessPointsRequest.h>
#include <alibabacloud/vpc/model/DescribeAccessPointsResult.h>
#include <json/json.h>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

using namespace AlibabaCloud;

namespace {
std::string required(const char *key) {
  const char *value = std::getenv(key);
  if (!value || !*value)
    throw std::runtime_error("Missing integration configuration");
  return value;
}

bool verify(const Sts::StsClient &client, std::string role,
            const std::string &session) {
  auto identity = client.getCallerIdentity(Sts::Model::GetCallerIdentityRequest());
  if (!identity.isSuccess())
    return false;
  std::string actual = identity.result().arn();
  if (actual.find("acs:sts::") == 0)
    actual.replace(0, 9, "acs:ram::");
  role.replace(role.find(":role/"), 6, ":assumed-role/");
  std::string expected = role + "/" + session;
  auto lower = [](unsigned char c) { return std::tolower(c); };
  std::transform(actual.begin(), actual.end(), actual.begin(), lower);
  std::transform(expected.begin(), expected.end(), expected.begin(), lower);
  return expected == actual;
}

// Exercise the generated models without building every product operation.
class ProductClient : public RpcServiceClient {
public:
  using RpcServiceClient::RpcServiceClient;
  using RpcServiceClient::makeRequest;
};

bool products(const Credentials &source, const ClientConfiguration &config,
              const std::string &session) {
  auto provider = std::make_shared<SimpleCredentialsProvider>(source);
  std::cout << "Location DescribeEndpoints" << std::endl;
  Location::Model::DescribeEndpointsRequest lookup;
  lookup.setId("cn-hangzhou");
  lookup.setServiceCode("ecs");
  lookup.setType("openAPI");
  auto endpoints = Location::LocationClient(source, config).describeEndpoints(lookup);
  if (!endpoints.isSuccess() || !endpoints.result().success() ||
      endpoints.result().requestId().empty() || endpoints.result().endpoints().empty() ||
      endpoints.result().endpoints().front().id != "cn-hangzhou")
    return false;

  std::cout << "ECS DescribeInstances (generated model)" << std::endl;
  Ecs::Model::DescribeInstancesRequest instances;
  instances.setInstanceName(session);
  instances.setPageSize(10);
  auto ecs = ProductClient("ecs", provider, config)
                 .makeRequest("ecs-cn-hangzhou.aliyuncs.com", instances);
  Json::Value data;
  if (!ecs.isSuccess() || !Json::Reader().parse(ecs.result(), data) ||
      !data["TotalCount"].isInt() || !data["Instances"].isObject())
    return false;
  Ecs::Model::DescribeInstancesResult result(ecs.result());
  if (result.requestId().empty() || result.getTotalCount() != data["TotalCount"].asInt())
    return false;

  std::cout << "ECS DescribeInstances (CommonRequest)" << std::endl;
  CommonRequest request(CommonRequest::RpcPattern);
  request.setScheme("https");
  request.setDomain("ecs-cn-hangzhou.aliyuncs.com");
  request.setHttpMethod(HttpRequest::Get);
  request.setVersion("2014-05-26");
  request.setQueryParameter("Action", "DescribeInstances");
  request.setQueryParameter("InstanceName", session);
  auto common = CommonClient(source, config).commonResponse(request);
  if (!common.isSuccess() || !Json::Reader().parse(common.result().payload(), data) ||
      data["RequestId"].asString().empty() || !data["Instances"].isObject() ||
      data["TotalCount"] != result.getTotalCount())
    return false;

  std::cout << "RDS DescribeRegions" << std::endl;
  auto rds = ProductClient("rds", provider, config)
                 .makeRequest("rds.aliyuncs.com", Rds::Model::DescribeRegionsRequest());
  if (!rds.isSuccess() || Rds::Model::DescribeRegionsResult(rds.result()).getRegions().empty())
    return false;

  std::cout << "VPC DescribeAccessPoints" << std::endl;
  auto vpc = ProductClient("vpc", provider, config)
                 .makeRequest("vpc.aliyuncs.com",
                              Vpc::Model::DescribeAccessPointsRequest());
  if (!vpc.isSuccess() || !Json::Reader().parse(vpc.result(), data) ||
      !data["TotalCount"].isInt())
    return false;
  Vpc::Model::DescribeAccessPointsResult points(vpc.result());
  return !points.requestId().empty() && points.getTotalCount() == data["TotalCount"].asInt();
}

bool run() {
  const auto role = required("ALIBABA_CLOUD_ROLE_ARN");
  const auto session = required("ALIBABA_CLOUD_ROLE_SESSION_NAME");
  const auto target = required("SDK_CI_TARGET_ROLE_ARN");
  const Credentials source(required("ALIBABA_CLOUD_ACCESS_KEY_ID"),
                           required("ALIBABA_CLOUD_ACCESS_KEY_SECRET"),
                           required("ALIBABA_CLOUD_SECURITY_TOKEN"));
  ClientConfiguration config("cn-hangzhou");
  Sts::StsClient first(source, config);
  if (role == target || !verify(first, role, session))
    return false;
  std::cout << "Verified OIDC session with GetCallerIdentity" << std::endl;

  Sts::Model::AssumeRoleRequest request;
  request.setMethod(HttpRequest::Post);
  request.setRoleArn(target);
  request.setRoleSessionName(session + "-chain");
  request.setExternalId("for-test");
  request.setDurationSeconds(900);
  auto result = first.assumeRole(request);
  if (!result.isSuccess())
    return false;
  const auto next = result.result().credentials();
  if (next.accessKeyId.empty() || next.accessKeySecret.empty() ||
      next.securityToken.empty() || next.securityToken == source.sessionToken())
    return false;
  Sts::StsClient second(Credentials(next.accessKeyId, next.accessKeySecret,
                                    next.securityToken), config);
  if (!verify(second, target, request.roleSessionName()))
    return false;
  std::cout << "Verified chained AssumeRole session" << std::endl;
  return products(source, config, session);
}
} // namespace

int main() {
  InitializeSdk();
  bool ok = false;
  try {
    ok = run();
  } catch (...) {
    // Never log signed URLs, temporary credentials or raw STS responses.
  }
  ShutdownSdk();
  std::cout << (ok ? "Verified 5 live product calls" : "Live integration failed")
            << std::endl;
  return ok ? 0 : 1;
}
