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

#include <alibabacloud/promotion/model/ClaimCodeRequest.h>

using AlibabaCloud::Promotion::Model::ClaimCodeRequest;

ClaimCodeRequest::ClaimCodeRequest()
    : RpcServiceRequest("promotion", "2016-12-20", "ClaimCode") {
  setMethod(HttpRequest::Method::Post);
}

ClaimCodeRequest::~ClaimCodeRequest() {}

std::string ClaimCodeRequest::getDefinitionCode() const {
  return definitionCode_;
}

void ClaimCodeRequest::setDefinitionCode(const std::string &definitionCode) {
  definitionCode_ = definitionCode;
  setParameter(std::string("definitionCode"), definitionCode);
}

long ClaimCodeRequest::getAliuid() const {
  return aliuid_;
}

void ClaimCodeRequest::setAliuid(long aliuid) {
  aliuid_ = aliuid;
  setParameter(std::string("aliuid"), std::to_string(aliuid));
}

