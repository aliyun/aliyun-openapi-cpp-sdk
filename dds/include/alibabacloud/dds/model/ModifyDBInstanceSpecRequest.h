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

#ifndef ALIBABACLOUD_DDS_MODEL_MODIFYDBINSTANCESPECREQUEST_H_
#define ALIBABACLOUD_DDS_MODEL_MODIFYDBINSTANCESPECREQUEST_H_

#include <alibabacloud/dds/DdsExport.h>
#include <alibabacloud/core/RpcServiceRequest.h>
#include <string>
#include <vector>
#include <map>

namespace AlibabaCloud {
namespace Dds {
namespace Model {
class ALIBABACLOUD_DDS_EXPORT ModifyDBInstanceSpecRequest : public RpcServiceRequest {
public:
	ModifyDBInstanceSpecRequest();
	~ModifyDBInstanceSpecRequest();
	long getResourceOwnerId() const;
	void setResourceOwnerId(long resourceOwnerId);
	std::string getDBInstanceStorage() const;
	void setDBInstanceStorage(const std::string &dBInstanceStorage);
	std::string getExtraParam() const;
	void setExtraParam(const std::string &extraParam);
	std::string getTargetSecondaryZoneId() const;
	void setTargetSecondaryZoneId(const std::string &targetSecondaryZoneId);
	std::string getCouponNo() const;
	void setCouponNo(const std::string &couponNo);
	std::string getTargetZoneId() const;
	void setTargetZoneId(const std::string &targetZoneId);
	std::string getBusinessInfo() const;
	void setBusinessInfo(const std::string &businessInfo);
	std::string getSearchNodeClass() const;
	void setSearchNodeClass(const std::string &searchNodeClass);
	bool getDryRun() const;
	void setDryRun(bool dryRun);
	std::string getFromApp() const;
	void setFromApp(const std::string &fromApp);
	long getOwnerId() const;
	void setOwnerId(long ownerId);
	std::string getDBInstanceClass() const;
	void setDBInstanceClass(const std::string &dBInstanceClass);
	long getSearchNodeCount() const;
	void setSearchNodeCount(long searchNodeCount);
	std::string getTargetHiddenZoneId() const;
	void setTargetHiddenZoneId(const std::string &targetHiddenZoneId);
	bool getAlignPrimaryZone() const;
	void setAlignPrimaryZone(bool alignPrimaryZone);
	std::string getOrderType() const;
	void setOrderType(const std::string &orderType);
	std::string getClientToken() const;
	void setClientToken(const std::string &clientToken);
	std::string getReadonlyReplicas() const;
	void setReadonlyReplicas(const std::string &readonlyReplicas);
	std::string getReplicationFactor() const;
	void setReplicationFactor(const std::string &replicationFactor);
	std::string getAccessKeyId() const;
	void setAccessKeyId(const std::string &accessKeyId);
	std::string getDeleteRoleIds() const;
	void setDeleteRoleIds(const std::string &deleteRoleIds);
	std::string getEffectiveTime() const;
	void setEffectiveTime(const std::string &effectiveTime);
	std::string getDBInstanceId() const;
	void setDBInstanceId(const std::string &dBInstanceId);
	bool getAutoPay() const;
	void setAutoPay(bool autoPay);
	std::string getResourceOwnerAccount() const;
	void setResourceOwnerAccount(const std::string &resourceOwnerAccount);
	std::string getOwnerAccount() const;
	void setOwnerAccount(const std::string &ownerAccount);
	long getSearchNodeStorage() const;
	void setSearchNodeStorage(long searchNodeStorage);
	std::string getTargetVswitchId() const;
	void setTargetVswitchId(const std::string &targetVswitchId);

private:
	long resourceOwnerId_;
	std::string dBInstanceStorage_;
	std::string extraParam_;
	std::string targetSecondaryZoneId_;
	std::string couponNo_;
	std::string targetZoneId_;
	std::string businessInfo_;
	std::string searchNodeClass_;
	bool dryRun_;
	std::string fromApp_;
	long ownerId_;
	std::string dBInstanceClass_;
	long searchNodeCount_;
	std::string targetHiddenZoneId_;
	bool alignPrimaryZone_;
	std::string orderType_;
	std::string clientToken_;
	std::string readonlyReplicas_;
	std::string replicationFactor_;
	std::string accessKeyId_;
	std::string deleteRoleIds_;
	std::string effectiveTime_;
	std::string dBInstanceId_;
	bool autoPay_;
	std::string resourceOwnerAccount_;
	std::string ownerAccount_;
	long searchNodeStorage_;
	std::string targetVswitchId_;
};
} // namespace Model
} // namespace Dds
} // namespace AlibabaCloud
#endif // !ALIBABACLOUD_DDS_MODEL_MODIFYDBINSTANCESPECREQUEST_H_
