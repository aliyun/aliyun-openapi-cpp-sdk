/*
 * Copyright 1999-2019 Alibaba Cloud All rights reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "Executor.h"
#include <alibabacloud/core/Runnable.h>

namespace AlibabaCloud {

Executor *Executor::self_ = nullptr;

Executor::Executor()
    : shutdown_(true), tasksQueue_(), tasksQueueMutex_(), thread_() {
  self_ = this;
}

Executor::~Executor() {
  self_ = nullptr;
  shutdown();
}

Executor *Executor::instance() { return self_; }

bool Executor::start() {
  if (!isShutdown())
    return true;

  auto threadMain = [this]() {
    for (;;) {
      Runnable *task;
      {
        // Check both predicates under the same mutex used by execute and
        // shutdown so a notification cannot be lost just before waiting.
        std::unique_lock<std::mutex> lock(tasksQueueMutex_);
        cv_.wait(lock, [this]() { return shutdown_ || !tasksQueue_.empty(); });
        if (shutdown_)
          return;
        task = tasksQueue_.front();
        tasksQueue_.pop();
      }
      if (task) {
        task->run();
        delete task;
      }
    }
  };

  shutdown_ = false;
  thread_ = std::thread(threadMain);
  return true;
}

bool Executor::isShutdown() const { return shutdown_; }

void Executor::execute(Runnable *task) {
  {
    std::lock_guard<std::mutex> lock(tasksQueueMutex_);
    if (isShutdown())
      return;
    tasksQueue_.push(task);
  }
  cv_.notify_one();
}

void Executor::shutdown() {
  std::queue<Runnable *> pending;
  {
    std::lock_guard<std::mutex> lock(tasksQueueMutex_);
    if (isShutdown())
      return;
    shutdown_ = true;
    pending.swap(tasksQueue_);
  }
  cv_.notify_one();
  while (!pending.empty()) {
    delete pending.front();
    pending.pop();
  }
  if (thread_.joinable())
    thread_.join();
}
} // namespace AlibabaCloud
