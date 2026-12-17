#ifndef ALIBABACLOUD_CORE_SIGNATUREVERSION_H_
#define ALIBABACLOUD_CORE_SIGNATUREVERSION_H_
namespace AlibabaCloud {
// Default inherits the client setting; V1 preserves the existing RPC/ROA protocol.
enum class SignatureVersion { Default, V1, V3, V4 };
}
#endif
