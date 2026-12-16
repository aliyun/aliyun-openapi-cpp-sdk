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

#include <alibabacloud/quickbi-public/model/QueryUserCreditUsageRequest.h>

using AlibabaCloud::Quickbi_public::Model::QueryUserCreditUsageRequest;

QueryUserCreditUsageRequest::QueryUserCreditUsageRequest()
    : RpcServiceRequest("quickbi-public", "2022-01-01", "QueryUserCreditUsage") {
  setMethod(HttpRequest::Method::Post);
}

QueryUserCreditUsageRequest::~QueryUserCreditUsageRequest() {}

std::string QueryUserCreditUsageRequest::getAccessPoint() const {
  return accessPoint_;
}

void QueryUserCreditUsageRequest::setAccessPoint(const std::string &accessPoint) {
  accessPoint_ = accessPoint;
  setParameter(std::string("AccessPoint"), accessPoint);
}

int QueryUserCreditUsageRequest::getPageNum() const {
  return pageNum_;
}

void QueryUserCreditUsageRequest::setPageNum(int pageNum) {
  pageNum_ = pageNum;
  setParameter(std::string("PageNum"), std::to_string(pageNum));
}

int QueryUserCreditUsageRequest::getPageSize() const {
  return pageSize_;
}

void QueryUserCreditUsageRequest::setPageSize(int pageSize) {
  pageSize_ = pageSize;
  setParameter(std::string("PageSize"), std::to_string(pageSize));
}

std::string QueryUserCreditUsageRequest::getSignType() const {
  return signType_;
}

void QueryUserCreditUsageRequest::setSignType(const std::string &signType) {
  signType_ = signType;
  setParameter(std::string("SignType"), signType);
}

std::string QueryUserCreditUsageRequest::getUserGroupIds() const {
  return userGroupIds_;
}

void QueryUserCreditUsageRequest::setUserGroupIds(const std::string &userGroupIds) {
  userGroupIds_ = userGroupIds;
  setParameter(std::string("UserGroupIds"), userGroupIds);
}

std::string QueryUserCreditUsageRequest::getUserIds() const {
  return userIds_;
}

void QueryUserCreditUsageRequest::setUserIds(const std::string &userIds) {
  userIds_ = userIds;
  setParameter(std::string("UserIds"), userIds);
}

