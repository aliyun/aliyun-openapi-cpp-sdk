#ifndef ALIBABACLOUD_CORE_MODERNSIGNATURECOMPOSER_H_
#define ALIBABACLOUD_CORE_MODERNSIGNATURECOMPOSER_H_
#include "ClientConfiguration.h"
#include "Credentials.h"
#include "ServiceRequest.h"
namespace AlibabaCloud {
class ALIBABACLOUD_CORE_EXPORT ModernSignatureComposer {
public:
  static SignatureVersion version(const ServiceRequest &, const ClientConfiguration &);
  static std::string region(const std::string &, const std::string &, const std::string &);
  static std::string canonicalRequest(HttpRequest::Method, const std::string &, const std::string &,
      const HttpRequest::HeaderCollection &, const std::string &);
  static std::string authorization(SignatureVersion, const Credentials &, const std::string &,
      const std::string &, const std::string &, const HttpRequest::HeaderCollection &, const std::string &);
  static HttpRequest build(const std::string &, const ServiceRequest &, HttpRequest::Method,
      const Credentials &, const ClientConfiguration &, bool,
      ServiceRequest::ParameterCollection, ServiceRequest::ParameterCollection);
};
}
#endif
