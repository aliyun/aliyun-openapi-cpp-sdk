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

#ifndef ALIBABACLOUD_QUICKBI_PUBLIC_MODEL_SETUSERCREDITLIMITREQUEST_H_
#define ALIBABACLOUD_QUICKBI_PUBLIC_MODEL_SETUSERCREDITLIMITREQUEST_H_

#include <alibabacloud/quickbi-public/Quickbi_publicExport.h>
#include <alibabacloud/core/RpcServiceRequest.h>
#include <string>
#include <vector>
#include <map>

namespace AlibabaCloud {
namespace Quickbi_public {
namespace Model {
class ALIBABACLOUD_QUICKBI_PUBLIC_EXPORT SetUserCreditLimitRequest : public RpcServiceRequest {
public:
	SetUserCreditLimitRequest();
	~SetUserCreditLimitRequest();
	std::string getAccessPoint() const;
	void setAccessPoint(const std::string &accessPoint);
	std::string getSignType() const;
	void setSignType(const std::string &signType);
	std::string getUserGroupIds() const;
	void setUserGroupIds(const std::string &userGroupIds);
	std::string getUserIds() const;
	void setUserIds(const std::string &userIds);
	double getCreditLimit() const;
	void setCreditLimit(double creditLimit);

private:
	std::string accessPoint_;
	std::string signType_;
	std::string userGroupIds_;
	std::string userIds_;
	double creditLimit_;
};
} // namespace Model
} // namespace Quickbi_public
} // namespace AlibabaCloud
#endif // !ALIBABACLOUD_QUICKBI_PUBLIC_MODEL_SETUSERCREDITLIMITREQUEST_H_
