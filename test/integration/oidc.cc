#include <alibabacloud/core/AlibabaCloud.h>
#include <alibabacloud/core/sts/StsClient.h>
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
  return verify(second, target, request.roleSessionName());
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
  std::cout << (ok ? "Verified chained AssumeRole session" : "STS verification failed")
            << std::endl;
  return ok ? 0 : 1;
}
