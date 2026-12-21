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

#ifndef ALIBABACLOUD_PROMOTION_MODEL_FINDLATESTUSERCODEREQUEST_H_
#define ALIBABACLOUD_PROMOTION_MODEL_FINDLATESTUSERCODEREQUEST_H_

#include <alibabacloud/promotion/PromotionExport.h>
#include <alibabacloud/core/RpcServiceRequest.h>
#include <string>
#include <vector>
#include <map>

namespace AlibabaCloud {
namespace Promotion {
namespace Model {
class ALIBABACLOUD_PROMOTION_EXPORT FindLatestUserCodeRequest : public RpcServiceRequest {
public:
	FindLatestUserCodeRequest();
	~FindLatestUserCodeRequest();
	std::string getDefinitionCode() const;
	void setDefinitionCode(const std::string &definitionCode);
	long getAliuid() const;
	void setAliuid(long aliuid);

private:
	std::string definitionCode_;
	long aliuid_;
};
} // namespace Model
} // namespace Promotion
} // namespace AlibabaCloud
#endif // !ALIBABACLOUD_PROMOTION_MODEL_FINDLATESTUSERCODEREQUEST_H_
