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

#ifndef ALIBABACLOUD_DDS_MODEL_TRANSFORMDBINSTANCETOECSREQUEST_H_
#define ALIBABACLOUD_DDS_MODEL_TRANSFORMDBINSTANCETOECSREQUEST_H_

#include <alibabacloud/dds/DdsExport.h>
#include <alibabacloud/core/RpcServiceRequest.h>
#include <string>
#include <vector>
#include <map>

namespace AlibabaCloud {
namespace Dds {
namespace Model {
class ALIBABACLOUD_DDS_EXPORT TransformDBInstanceToEcsRequest : public RpcServiceRequest {
public:
	TransformDBInstanceToEcsRequest();
	~TransformDBInstanceToEcsRequest();
	std::string getCouponNo() const;
	void setCouponNo(const std::string &couponNo);
	int getStorage() const;
	void setStorage(int storage);
	std::string getAccessKeyId() const;
	void setAccessKeyId(const std::string &accessKeyId);
	std::string getEffectiveTime() const;
	void setEffectiveTime(const std::string &effectiveTime);
	std::string getDBInstanceId() const;
	void setDBInstanceId(const std::string &dBInstanceId);
	std::string getDBInstanceStorageType() const;
	void setDBInstanceStorageType(const std::string &dBInstanceStorageType);
	bool getAutoPay() const;
	void setAutoPay(bool autoPay);
	std::string getTargetClass() const;
	void setTargetClass(const std::string &targetClass);
	std::string getOrderType() const;
	void setOrderType(const std::string &orderType);

private:
	std::string couponNo_;
	int storage_;
	std::string accessKeyId_;
	std::string effectiveTime_;
	std::string dBInstanceId_;
	std::string dBInstanceStorageType_;
	bool autoPay_;
	std::string targetClass_;
	std::string orderType_;
};
} // namespace Model
} // namespace Dds
} // namespace AlibabaCloud
#endif // !ALIBABACLOUD_DDS_MODEL_TRANSFORMDBINSTANCETOECSREQUEST_H_
