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

#include <alibabacloud/dds/model/DescribeAccountRolesRequest.h>

using AlibabaCloud::Dds::Model::DescribeAccountRolesRequest;

DescribeAccountRolesRequest::DescribeAccountRolesRequest()
    : RpcServiceRequest("dds", "2015-12-01", "DescribeAccountRoles") {
  setMethod(HttpRequest::Method::Post);
}

DescribeAccountRolesRequest::~DescribeAccountRolesRequest() {}

std::string DescribeAccountRolesRequest::getAccessKeyId() const {
  return accessKeyId_;
}

void DescribeAccountRolesRequest::setAccessKeyId(const std::string &accessKeyId) {
  accessKeyId_ = accessKeyId;
  setParameter(std::string("AccessKeyId"), accessKeyId);
}

std::string DescribeAccountRolesRequest::getDBInstanceId() const {
  return dBInstanceId_;
}

void DescribeAccountRolesRequest::setDBInstanceId(const std::string &dBInstanceId) {
  dBInstanceId_ = dBInstanceId;
  setParameter(std::string("DBInstanceId"), dBInstanceId);
}

std::string DescribeAccountRolesRequest::getDBName() const {
  return dBName_;
}

void DescribeAccountRolesRequest::setDBName(const std::string &dBName) {
  dBName_ = dBName;
  setParameter(std::string("DBName"), dBName);
}

