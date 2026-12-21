#include "../fixture.h"
#include <alibabacloud/rds/model/DescribeDBInstancesRequest.h>
#include <alibabacloud/rds/model/DescribeDBInstancesResult.h>

using namespace AlibabaCloud;
using namespace AlibabaCloud::Rds;

namespace {
TEST(rds, describeDBInstances) {
  RpcFixture client("rds");
  client.action = "DescribeDBInstances";
  client.payload = R"({"TotalRecordCount":3})";
  Model::DescribeDBInstancesRequest request;
  request.setPageSize(10);
  client.query = "PageSize=10";
  auto outcome = client.send(request);
  ASSERT_TRUE(outcome.isSuccess());
  Model::DescribeDBInstancesResult result(outcome.result());
  EXPECT_EQ(3, result.getTotalRecordCount());
}
} // namespace
