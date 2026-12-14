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

#ifndef ALIBABACLOUD_DDS_MODEL_MODIFYNODESPECREQUEST_H_
#define ALIBABACLOUD_DDS_MODEL_MODIFYNODESPECREQUEST_H_

#include <alibabacloud/dds/DdsExport.h>
#include <alibabacloud/core/RpcServiceRequest.h>
#include <string>
#include <vector>
#include <map>

namespace AlibabaCloud {
namespace Dds {
namespace Model {
class ALIBABACLOUD_DDS_EXPORT ModifyNodeSpecRequest : public RpcServiceRequest {
public:
	ModifyNodeSpecRequest();
	~ModifyNodeSpecRequest();
	long getResourceOwnerId() const;
	void setResourceOwnerId(long resourceOwnerId);
	std::string getClientToken() const;
	void setClientToken(const std::string &clientToken);
	int getReadonlyReplicas() const;
	void setReadonlyReplicas(int readonlyReplicas);
	std::string getTargetSecondaryZoneId() const;
	void setTargetSecondaryZoneId(const std::string &targetSecondaryZoneId);
	std::string getCouponNo() const;
	void setCouponNo(const std::string &couponNo);
	std::string getNodeClass() const;
	void setNodeClass(const std::string &nodeClass);
	std::string getAccessKeyId() const;
	void setAccessKeyId(const std::string &accessKeyId);
	std::string getTargetZoneId() const;
	void setTargetZoneId(const std::string &targetZoneId);
	std::string getEffectiveTime() const;
	void setEffectiveTime(const std::string &effectiveTime);
	std::string getDBInstanceId() const;
	void setDBInstanceId(const std::string &dBInstanceId);
	std::string getSwitchTime() const;
	void setSwitchTime(const std::string &switchTime);
	std::string getNodeId() const;
	void setNodeId(const std::string &nodeId);
	std::string getBusinessInfo() const;
	void setBusinessInfo(const std::string &businessInfo);
	bool getDryRun() const;
	void setDryRun(bool dryRun);
	bool getAutoPay() const;
	void setAutoPay(bool autoPay);
	std::string getFromApp() const;
	void setFromApp(const std::string &fromApp);
	std::string getResourceOwnerAccount() const;
	void setResourceOwnerAccount(const std::string &resourceOwnerAccount);
	int getNodeStorage() const;
	void setNodeStorage(int nodeStorage);
	std::string getOwnerAccount() const;
	void setOwnerAccount(const std::string &ownerAccount);
	std::string getTargetVswitchId() const;
	void setTargetVswitchId(const std::string &targetVswitchId);
	long getOwnerId() const;
	void setOwnerId(long ownerId);
	std::string getTargetHiddenZoneId() const;
	void setTargetHiddenZoneId(const std::string &targetHiddenZoneId);
	bool getAlignPrimaryZone() const;
	void setAlignPrimaryZone(bool alignPrimaryZone);
	std::string getOrderType() const;
	void setOrderType(const std::string &orderType);

private:
	long resourceOwnerId_;
	std::string clientToken_;
	int readonlyReplicas_;
	std::string targetSecondaryZoneId_;
	std::string couponNo_;
	std::string nodeClass_;
	std::string accessKeyId_;
	std::string targetZoneId_;
	std::string effectiveTime_;
	std::string dBInstanceId_;
	std::string switchTime_;
	std::string nodeId_;
	std::string businessInfo_;
	bool dryRun_;
	bool autoPay_;
	std::string fromApp_;
	std::string resourceOwnerAccount_;
	int nodeStorage_;
	std::string ownerAccount_;
	std::string targetVswitchId_;
	long ownerId_;
	std::string targetHiddenZoneId_;
	bool alignPrimaryZone_;
	std::string orderType_;
};
} // namespace Model
} // namespace Dds
} // namespace AlibabaCloud
#endif // !ALIBABACLOUD_DDS_MODEL_MODIFYNODESPECREQUEST_H_
