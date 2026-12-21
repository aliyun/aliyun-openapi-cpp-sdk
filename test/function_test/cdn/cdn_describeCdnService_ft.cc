#include "../fixture.h"
#include <alibabacloud/cdn/model/DescribeCdnServiceRequest.h>
#include <alibabacloud/cdn/model/DescribeCdnServiceResult.h>

using namespace AlibabaCloud;
using namespace AlibabaCloud::Cdn;

namespace {
TEST(cdn, describeCdnService) {
  RpcFixture client("cdn");
  client.action = "DescribeCdnService";
  client.payload = R"({"InternetChargeType":"PayByTraffic"})";
  Model::DescribeCdnServiceRequest request;
  auto outcome = client.send(request);
  ASSERT_TRUE(outcome.isSuccess());
  Model::DescribeCdnServiceResult result(outcome.result());
  EXPECT_EQ("PayByTraffic", result.getInternetChargeType());
}
} // namespace
