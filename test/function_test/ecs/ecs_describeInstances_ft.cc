#include "../fixture.h"
#include <alibabacloud/ecs/model/DescribeInstancesRequest.h>
#include <alibabacloud/ecs/model/DescribeInstancesResult.h>
#include <alibabacloud/ecs/model/DeleteInstanceRequest.h>
#include <alibabacloud/core/CommonClient.h>
#include <alibabacloud/core/sts/StsClient.h>

using namespace AlibabaCloud;
using namespace AlibabaCloud::Ecs;

namespace {
TEST(ecs, describeInstances) {
  RpcFixture client("ecs");
  client.action = "DescribeInstances";
  client.payload = R"({"TotalCount":3})";
  Model::DescribeInstancesRequest request;
  request.setPageSize(10);
  client.query = "PageSize=10";
  auto outcome = client.send(request);
  ASSERT_TRUE(outcome.isSuccess());
  Model::DescribeInstancesResult result(outcome.result());
  EXPECT_EQ(3, result.getTotalCount());
}

TEST(ecs, deleteInstance) {
  RpcFixture client("ecs");
  client.action = "DeleteInstance";
  client.query = "InstanceId=non-exist-ecs-instance";
  client.status = 400;
  client.payload = R"({"Code":"InvalidInstanceId.NotFound","Message":"The specified InstanceId does not exist."})";
  Model::DeleteInstanceRequest request;
  request.setInstanceId("non-exist-ecs-instance");
  auto outcome = client.send(request);
  ASSERT_FALSE(outcome.isSuccess());
  EXPECT_EQ("InvalidInstanceId.NotFound", outcome.error().errorCode());
  EXPECT_EQ("The specified InstanceId does not exist.", outcome.error().errorMessage());
}

void describeViaCommon(const Credentials &credentials) {
  FixtureClient<CommonClient> client(credentials, fixtureConfig());
  client.action = "DescribeInstances";
  if (!credentials.sessionToken().empty())
    client.query = "SecurityToken=fixture-token";
  client.payload = R"({"TotalCount":1,"PageNumber":1,"PageSize":10,"Instances":{"Instance":[{"InstanceId":"i-fixture"}]}})";
  CommonRequest request(CommonRequest::RpcPattern);
  request.setScheme("https");
  request.setDomain("fixture.invalid");
  request.setHttpMethod(HttpRequest::Get);
  request.setVersion("2014-05-26");
  request.setQueryParameter("Action", client.action);
  auto outcome = client.commonResponse(request);
  ASSERT_TRUE(outcome.isSuccess());
  EXPECT_EQ(client.payload, outcome.result().payload());
}

TEST(ecs, describeInstancesViaCommonRequest) {
  describeViaCommon(Credentials(key, secret));
}

TEST(ecs, describeInstancesViaCommonRequestAndStsAssumeRole) {
  FixtureClient<Sts::StsClient> sts(Credentials(key, secret), fixtureConfig());
  sts.action = "AssumeRole";
  sts.query = "ExternalId=for-test";
  sts.payload = R"({"Credentials":{"AccessKeyId":"session-id","AccessKeySecret":"session-secret","SecurityToken":"fixture-token"}})";
  Sts::Model::AssumeRoleRequest request;
  request.setRoleArn("acs:ram::1234567890123456:role/test");
  request.setRoleSessionName("fixture");
  request.setDurationSeconds(900);
  request.setExternalId("for-test");
  auto outcome = sts.assumeRole(request);
  ASSERT_TRUE(outcome.isSuccess());
  auto session = outcome.result().credentials();
  ASSERT_EQ("fixture-token", session.securityToken);
  describeViaCommon(Credentials(session.accessKeyId, session.accessKeySecret,
                                session.securityToken));
}

void checkTimeout(bool setClient, bool setRequest) {
  auto config = fixtureConfig();
  if (setClient) {
    config.setConnectTimeout(1);
    config.setReadTimeout(123);
  }
  RpcFixture client("ecs", config);
  client.action = "DescribeInstances";
  client.connect = setRequest ? 11 : 1;
  client.read = setRequest ? 213 : 123;
  Model::DescribeInstancesRequest request;
  request.setPageSize(10);
  if (setRequest) {
    request.setConnectTimeout(11);
    request.setReadTimeout(213);
  }
  auto outcome = client.send(request);
  EXPECT_EQ("OperationTimeoutError", outcome.error().errorCode());
  EXPECT_EQ("fixture transport timeout", outcome.error().errorMessage());
}

TEST(ecs, describeInstancesClientTimeout) { checkTimeout(true, false); }
TEST(ecs, describeInstancesRequestTimeout) { checkTimeout(false, true); }
TEST(ecs, describeInstancesClientRequestTimeout) { checkTimeout(true, true); }
} // namespace
