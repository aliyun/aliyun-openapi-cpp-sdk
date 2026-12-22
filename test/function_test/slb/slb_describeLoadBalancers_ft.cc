#include "../fixture.h"
#include <alibabacloud/slb/model/DescribeLoadBalancersRequest.h>
#include <alibabacloud/slb/model/DescribeLoadBalancersResult.h>

using namespace AlibabaCloud;
using namespace AlibabaCloud::Slb;

namespace {
TEST(slb, describeLoadBalancers) {
  RpcFixture client("slb");
  client.action = "DescribeLoadBalancers";
  client.payload = R"({"TotalCount":3})";
  Model::DescribeLoadBalancersRequest request;
  request.setPageSize(10);
  client.query = "PageSize=10";
  auto outcome = client.send(request);
  ASSERT_TRUE(outcome.isSuccess());
  Model::DescribeLoadBalancersResult result(outcome.result());
  EXPECT_EQ(3, result.getTotalCount());
}
} // namespace
