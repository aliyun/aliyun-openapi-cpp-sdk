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

#include <alibabacloud/quickbi-public/model/SetUserCreditLimitRequest.h>

using AlibabaCloud::Quickbi_public::Model::SetUserCreditLimitRequest;

SetUserCreditLimitRequest::SetUserCreditLimitRequest()
    : RpcServiceRequest("quickbi-public", "2022-01-01", "SetUserCreditLimit") {
  setMethod(HttpRequest::Method::Post);
}

SetUserCreditLimitRequest::~SetUserCreditLimitRequest() {}

std::string SetUserCreditLimitRequest::getAccessPoint() const {
  return accessPoint_;
}

void SetUserCreditLimitRequest::setAccessPoint(const std::string &accessPoint) {
  accessPoint_ = accessPoint;
  setParameter(std::string("AccessPoint"), accessPoint);
}

std::string SetUserCreditLimitRequest::getSignType() const {
  return signType_;
}

void SetUserCreditLimitRequest::setSignType(const std::string &signType) {
  signType_ = signType;
  setParameter(std::string("SignType"), signType);
}

std::string SetUserCreditLimitRequest::getUserGroupIds() const {
  return userGroupIds_;
}

void SetUserCreditLimitRequest::setUserGroupIds(const std::string &userGroupIds) {
  userGroupIds_ = userGroupIds;
  setParameter(std::string("UserGroupIds"), userGroupIds);
}

std::string SetUserCreditLimitRequest::getUserIds() const {
  return userIds_;
}

void SetUserCreditLimitRequest::setUserIds(const std::string &userIds) {
  userIds_ = userIds;
  setParameter(std::string("UserIds"), userIds);
}

double SetUserCreditLimitRequest::getCreditLimit() const {
  return creditLimit_;
}

void SetUserCreditLimitRequest::setCreditLimit(double creditLimit) {
  creditLimit_ = creditLimit;
  setParameter(std::string("CreditLimit"), std::to_string(creditLimit));
}

