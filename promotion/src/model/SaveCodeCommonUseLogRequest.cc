/*
 * Copyright 2009-2017 Alibaba Cloud All rights reserved.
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

#include <alibabacloud/promotion/model/SaveCodeCommonUseLogRequest.h>

using AlibabaCloud::Promotion::Model::SaveCodeCommonUseLogRequest;

SaveCodeCommonUseLogRequest::SaveCodeCommonUseLogRequest()
    : RpcServiceRequest("promotion", "2016-12-20", "SaveCodeCommonUseLog") {
  setMethod(HttpRequest::Method::Post);
}

SaveCodeCommonUseLogRequest::~SaveCodeCommonUseLogRequest() {}

long SaveCodeCommonUseLogRequest::getCodeId() const {
  return codeId_;
}

void SaveCodeCommonUseLogRequest::setCodeId(long codeId) {
  codeId_ = codeId;
  setParameter(std::string("codeId"), std::to_string(codeId));
}

std::string SaveCodeCommonUseLogRequest::getUsedScene() const {
  return usedScene_;
}

void SaveCodeCommonUseLogRequest::setUsedScene(const std::string &usedScene) {
  usedScene_ = usedScene;
  setParameter(std::string("usedScene"), usedScene);
}

std::string SaveCodeCommonUseLogRequest::getMemo() const {
  return memo_;
}

void SaveCodeCommonUseLogRequest::setMemo(const std::string &memo) {
  memo_ = memo;
  setParameter(std::string("memo"), memo);
}

long SaveCodeCommonUseLogRequest::getUsedAliyunId() const {
  return usedAliyunId_;
}

void SaveCodeCommonUseLogRequest::setUsedAliyunId(long usedAliyunId) {
  usedAliyunId_ = usedAliyunId;
  setParameter(std::string("usedAliyunId"), std::to_string(usedAliyunId));
}

std::string SaveCodeCommonUseLogRequest::getUsedTime() const {
  return usedTime_;
}

void SaveCodeCommonUseLogRequest::setUsedTime(const std::string &usedTime) {
  usedTime_ = usedTime;
  setParameter(std::string("usedTime"), usedTime);
}

