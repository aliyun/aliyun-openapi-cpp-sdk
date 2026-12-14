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

#ifndef ALIBABACLOUD_DDS_MODEL_CREATENODEREQUEST_H_
#define ALIBABACLOUD_DDS_MODEL_CREATENODEREQUEST_H_

#include <alibabacloud/dds/DdsExport.h>
#include <alibabacloud/core/RpcServiceRequest.h>
#include <string>
#include <vector>
#include <map>

namespace AlibabaCloud {
namespace Dds {
namespace Model {
class ALIBABACLOUD_DDS_EXPORT CreateNodeRequest : public RpcServiceRequest {
public:
	CreateNodeRequest();
	~CreateNodeRequest();
	long getResourceOwnerId() const;
	void setResourceOwnerId(long resourceOwnerId);
	std::string getNodeType() const;
	void setNodeType(const std::string &nodeType);
	std::string getClientToken() const;
	void setClientToken(const std::string &clientToken);
	int getReadonlyReplicas() const;
	void setReadonlyReplicas(int readonlyReplicas);
	std::string getCouponNo() const;
	void setCouponNo(const std::string &couponNo);
	std::string getNodeClass() const;
	void setNodeClass(const std::string &nodeClass);
	std::string getAccessKeyId() const;
	void setAccessKeyId(const std::string &accessKeyId);
	bool getShardDirect() const;
	void setShardDirect(bool shardDirect);
	std::string getAccountName() const;
	void setAccountName(const std::string &accountName);
	std::string getDBInstanceId() const;
	void setDBInstanceId(const std::string &dBInstanceId);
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
	long getOwnerId() const;
	void setOwnerId(long ownerId);
	std::string getSearchDBInstanceClass() const;
	void setSearchDBInstanceClass(const std::string &searchDBInstanceClass);
	std::string getAccountPassword() const;
	void setAccountPassword(const std::string &accountPassword);
	int getSearchNodeCount() const;
	void setSearchNodeCount(int searchNodeCount);
	int getSearchStorage() const;
	void setSearchStorage(int searchStorage);

private:
	long resourceOwnerId_;
	std::string nodeType_;
	std::string clientToken_;
	int readonlyReplicas_;
	std::string couponNo_;
	std::string nodeClass_;
	std::string accessKeyId_;
	bool shardDirect_;
	std::string accountName_;
	std::string dBInstanceId_;
	std::string businessInfo_;
	bool dryRun_;
	bool autoPay_;
	std::string fromApp_;
	std::string resourceOwnerAccount_;
	int nodeStorage_;
	std::string ownerAccount_;
	long ownerId_;
	std::string searchDBInstanceClass_;
	std::string accountPassword_;
	int searchNodeCount_;
	int searchStorage_;
};
} // namespace Model
} // namespace Dds
} // namespace AlibabaCloud
#endif // !ALIBABACLOUD_DDS_MODEL_CREATENODEREQUEST_H_
