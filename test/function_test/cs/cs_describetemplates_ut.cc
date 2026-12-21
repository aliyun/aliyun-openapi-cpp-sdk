#include <iostream>
#include "../fixture.h"
#include "gtest/gtest.h"
#include "alibabacloud/core/AlibabaCloud.h"
#include "alibabacloud/cs/model/DescribeClustersRequest.h"

using namespace std;
using namespace AlibabaCloud;
using namespace AlibabaCloud::CS;

namespace {
  TEST(cs, DescribeClustersClientTimeout) {

    InitializeSdk();
    ClientConfiguration configuration("cn-hangzhou");
    configuration.setConnectTimeout(1);
    configuration.setReadTimeout(123);

    RoaFixture client("cs", configuration);
    Model::DescribeClustersRequest request;
    client.path = "/clusters";
    client.connect = 1;
    client.read = 123;
    auto outcome = client.send(request);
    EXPECT_TRUE(outcome.error().errorCode() == "OperationTimeoutError");
    EXPECT_EQ("fixture transport timeout", outcome.error().errorMessage());
    ShutdownSdk();
  }

  TEST(cs, DescribeClustersRequstTimeout) {

    InitializeSdk();
    ClientConfiguration configuration("cn-hangzhou");
    RoaFixture client("cs", configuration);
    Model::DescribeClustersRequest request;
    request.setConnectTimeout(11);
    request.setReadTimeout(213);
    client.path = "/clusters";
    client.connect = 11;
    client.read = 213;
    auto outcome = client.send(request);
    EXPECT_TRUE(outcome.error().errorCode() == "OperationTimeoutError");
    EXPECT_EQ("fixture transport timeout", outcome.error().errorMessage());
    ShutdownSdk();
  }

  TEST(cs, DescribeClustersClientRequstTimeout) {

    InitializeSdk();
    ClientConfiguration configuration("cn-hangzhou");
    configuration.setConnectTimeout(1);
    configuration.setReadTimeout(123);

    RoaFixture client("cs", configuration);
    Model::DescribeClustersRequest request;
    request.setConnectTimeout(11);
    request.setReadTimeout(213);
    client.path = "/clusters";
    client.connect = 11;
    client.read = 213;
    auto outcome = client.send(request);
    EXPECT_TRUE(outcome.error().errorCode() == "OperationTimeoutError");
    EXPECT_EQ("fixture transport timeout", outcome.error().errorMessage());
    ShutdownSdk();
  }
}
