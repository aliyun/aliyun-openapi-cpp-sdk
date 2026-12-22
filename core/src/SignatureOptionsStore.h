#ifndef CORE_SRC_SIGNATUREOPTIONSSTORE_H_
#define CORE_SRC_SIGNATUREOPTIONSSTORE_H_

#include <alibabacloud/core/SignatureVersion.h>
#include <map>
#include <mutex>
#include <string>
#include <utility>

namespace AlibabaCloud {
namespace Detail {

// Exported value types keep their original layout. Only opt-in objects need
// a registry entry, and their out-of-line special members own its lifetime.
template <class Owner, SignatureVersion DefaultVersion>
class SignatureOptionsStore {
public:
  struct Options {
    SignatureVersion version = DefaultVersion;
    std::string suffix;
  };

  static SignatureOptionsStore &instance() {
    // SDK objects may be destroyed during static teardown in another module.
    static auto *store = new SignatureOptionsStore;
    return *store;
  }

  Options get(const Owner *owner) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto found = options_.find(owner);
    return found == options_.end() ? Options{} : found->second;
  }

  void setVersion(const Owner *owner, SignatureVersion version) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto found = options_.find(owner);
    if (found == options_.end()) {
      if (version != DefaultVersion)
        options_[owner].version = version;
    } else {
      found->second.version = version;
      if (isDefault(found->second))
        options_.erase(found);
    }
  }

  void setSuffix(const Owner *owner, const std::string &suffix) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto found = options_.find(owner);
    if (found == options_.end()) {
      if (!suffix.empty()) {
        Options value;
        value.suffix = suffix;
        options_.emplace(owner, std::move(value));
      }
    } else {
      found->second.suffix = suffix;
      if (isDefault(found->second))
        options_.erase(found);
    }
  }

  void copy(const Owner *destination, const Owner *source, bool move = false) {
    if (destination == source)
      return;
    std::lock_guard<std::mutex> lock(mutex_);
    const auto from = options_.find(source);
    if (from == options_.end()) {
      options_.erase(destination);
      return;
    }
    const auto to = options_.find(destination);
    if (to == options_.end())
      options_.emplace(destination, from->second);
    else
      to->second = from->second;
    if (move)
      options_.erase(from);
  }

  void erase(const Owner *owner) {
    std::lock_guard<std::mutex> lock(mutex_);
    options_.erase(owner);
  }

private:
  static bool isDefault(const Options &value) {
    return value.version == DefaultVersion && value.suffix.empty();
  }

  std::mutex mutex_;
  std::map<const Owner *, Options> options_;
};

} // namespace Detail
} // namespace AlibabaCloud
#endif
