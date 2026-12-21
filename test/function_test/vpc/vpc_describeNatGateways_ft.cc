#include "../fixture.h"
#include <alibabacloud/vpc/model/DescribeNatGatewaysRequest.h>
#include <alibabacloud/vpc/model/DescribeNatGatewaysResult.h>

using namespace AlibabaCloud;
using namespace AlibabaCloud::Vpc;

namespace {
TEST(vpc, describeNatGateways) {
  RpcFixture client("vpc");
  client.action = "DescribeNatGateways";
  client.payload = R"({"TotalCount":3})";
  Model::DescribeNatGatewaysRequest request;
  request.setPageSize(10);
  client.query = "PageSize=10";
  auto outcome = client.send(request);
  ASSERT_TRUE(outcome.isSuccess());
  Model::DescribeNatGatewaysResult result(outcome.result());
  EXPECT_EQ(3, result.getTotalCount());
}
} // namespace
