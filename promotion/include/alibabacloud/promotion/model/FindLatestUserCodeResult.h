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

#ifndef ALIBABACLOUD_PROMOTION_MODEL_FINDLATESTUSERCODERESULT_H_
#define ALIBABACLOUD_PROMOTION_MODEL_FINDLATESTUSERCODERESULT_H_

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
			class ALIBABACLOUD_PROMOTION_EXPORT FindLatestUserCodeResult : public ServiceResult
			{
			public:
				struct PromotionCode
				{
					int restrictSingleUser;
					int suitableCrow;
					int restrictAllUser;
					long ownerId;
					std::string activityCode;
					std::string effectiveTime;
					std::string promotionCode;
					int niche;
					long ownerHid;
					int id;
					std::string expireTime;
				};


				FindLatestUserCodeResult();
				explicit FindLatestUserCodeResult(const std::string &payload);
				~FindLatestUserCodeResult();
				std::string getMsg()const;
				std::vector<PromotionCode> getdata()const;
				std::string getCode()const;

			protected:
				void parse(const std::string &payload);
			private:
				std::string msg_;
				std::vector<PromotionCode> data_;
				std::string code_;

			};
		}
	}
}
#endif // !ALIBABACLOUD_PROMOTION_MODEL_FINDLATESTUSERCODERESULT_H_