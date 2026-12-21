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

#include <alibabacloud/promotion/model/GetClickDetailRequest.h>

using AlibabaCloud::Promotion::Model::GetClickDetailRequest;

GetClickDetailRequest::GetClickDetailRequest()
    : RpcServiceRequest("promotion", "2016-12-20", "GetClickDetail") {
  setMethod(HttpRequest::Method::Post);
}

GetClickDetailRequest::~GetClickDetailRequest() {}

std::string GetClickDetailRequest::getChannel() const {
  return channel_;
}

void GetClickDetailRequest::setChannel(const std::string &channel) {
  channel_ = channel;
  setParameter(std::string("channel"), channel);
}

bool GetClickDetailRequest::getNeedToDecrypt() const {
  return needToDecrypt_;
}

void GetClickDetailRequest::setNeedToDecrypt(bool needToDecrypt) {
  needToDecrypt_ = needToDecrypt;
  setParameter(std::string("needToDecrypt"), needToDecrypt ? "true" : "false");
}

