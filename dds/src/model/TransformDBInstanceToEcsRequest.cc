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

#include <alibabacloud/dds/model/TransformDBInstanceToEcsRequest.h>

using AlibabaCloud::Dds::Model::TransformDBInstanceToEcsRequest;

TransformDBInstanceToEcsRequest::TransformDBInstanceToEcsRequest()
    : RpcServiceRequest("dds", "2015-12-01", "TransformDBInstanceToEcs") {
  setMethod(HttpRequest::Method::Post);
}

TransformDBInstanceToEcsRequest::~TransformDBInstanceToEcsRequest() {}

std::string TransformDBInstanceToEcsRequest::getCouponNo() const {
  return couponNo_;
}

void TransformDBInstanceToEcsRequest::setCouponNo(const std::string &couponNo) {
  couponNo_ = couponNo;
  setParameter(std::string("CouponNo"), couponNo);
}

int TransformDBInstanceToEcsRequest::getStorage() const {
  return storage_;
}

void TransformDBInstanceToEcsRequest::setStorage(int storage) {
  storage_ = storage;
  setParameter(std::string("Storage"), std::to_string(storage));
}

std::string TransformDBInstanceToEcsRequest::getAccessKeyId() const {
  return accessKeyId_;
}

void TransformDBInstanceToEcsRequest::setAccessKeyId(const std::string &accessKeyId) {
  accessKeyId_ = accessKeyId;
  setParameter(std::string("AccessKeyId"), accessKeyId);
}

std::string TransformDBInstanceToEcsRequest::getEffectiveTime() const {
  return effectiveTime_;
}

void TransformDBInstanceToEcsRequest::setEffectiveTime(const std::string &effectiveTime) {
  effectiveTime_ = effectiveTime;
  setParameter(std::string("EffectiveTime"), effectiveTime);
}

std::string TransformDBInstanceToEcsRequest::getDBInstanceId() const {
  return dBInstanceId_;
}

void TransformDBInstanceToEcsRequest::setDBInstanceId(const std::string &dBInstanceId) {
  dBInstanceId_ = dBInstanceId;
  setParameter(std::string("DBInstanceId"), dBInstanceId);
}

std::string TransformDBInstanceToEcsRequest::getDBInstanceStorageType() const {
  return dBInstanceStorageType_;
}

void TransformDBInstanceToEcsRequest::setDBInstanceStorageType(const std::string &dBInstanceStorageType) {
  dBInstanceStorageType_ = dBInstanceStorageType;
  setParameter(std::string("DBInstanceStorageType"), dBInstanceStorageType);
}

bool TransformDBInstanceToEcsRequest::getAutoPay() const {
  return autoPay_;
}

void TransformDBInstanceToEcsRequest::setAutoPay(bool autoPay) {
  autoPay_ = autoPay;
  setParameter(std::string("AutoPay"), autoPay ? "true" : "false");
}

std::string TransformDBInstanceToEcsRequest::getTargetClass() const {
  return targetClass_;
}

void TransformDBInstanceToEcsRequest::setTargetClass(const std::string &targetClass) {
  targetClass_ = targetClass;
  setParameter(std::string("TargetClass"), targetClass);
}

std::string TransformDBInstanceToEcsRequest::getOrderType() const {
  return orderType_;
}

void TransformDBInstanceToEcsRequest::setOrderType(const std::string &orderType) {
  orderType_ = orderType;
  setParameter(std::string("OrderType"), orderType);
}

