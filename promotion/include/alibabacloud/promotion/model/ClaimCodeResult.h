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

#ifndef ALIBABACLOUD_PROMOTION_MODEL_CLAIMCODERESULT_H_
#define ALIBABACLOUD_PROMOTION_MODEL_CLAIMCODERESULT_H_

#include <string>
#include <vector>
#include <utility>
#include <alibabacloud/core/ServiceResult.h>
#include <alibabacloud/promotion/PromotionExport.h>

namespace AlibabaCloud
{
	namespace Promotion
	{
		namespace Model
		{
			class ALIBABACLOUD_PROMOTION_EXPORT ClaimCodeResult : public ServiceResult
			{
			public:


				ClaimCodeResult();
				explicit ClaimCodeResult(const std::string &payload);
				~ClaimCodeResult();
				std::string getMsg()const;
				int getRestrictSingleUser()const;
				int getRestrictAllUser()const;
				std::string getEffectiveTime()const;
				std::string getActivityCode()const;
				std::string getPromotionCode()const;
				long getOwnerHid()const;
				std::string getCode()const;
				int getSuitableCrow()const;
				long getOwnerId()const;
				int getNiche()const;
				int getId()const;
				std::string getExpireTime()const;

			protected:
				void parse(const std::string &payload);
			private:
				std::string msg_;
				int restrictSingleUser_;
				int restrictAllUser_;
				std::string effectiveTime_;
				std::string activityCode_;
				std::string promotionCode_;
				long ownerHid_;
				std::string code_;
				int suitableCrow_;
				long ownerId_;
				int niche_;
				int id_;
				std::string expireTime_;

			};
		}
	}
}
#endif // !ALIBABACLOUD_PROMOTION_MODEL_CLAIMCODERESULT_H_