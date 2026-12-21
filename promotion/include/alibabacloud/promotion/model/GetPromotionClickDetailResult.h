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

#ifndef ALIBABACLOUD_PROMOTION_MODEL_GETPROMOTIONCLICKDETAILRESULT_H_
#define ALIBABACLOUD_PROMOTION_MODEL_GETPROMOTIONCLICKDETAILRESULT_H_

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
			class ALIBABACLOUD_PROMOTION_EXPORT GetPromotionClickDetailResult : public ServiceResult
			{
			public:


				GetPromotionClickDetailResult();
				explicit GetPromotionClickDetailResult(const std::string &payload);
				~GetPromotionClickDetailResult();
				std::string getMsg()const;
				int getClickType()const;
				std::string getClickUrl()const;
				int getClickKey()const;
				std::string getMedia()const;
				std::string getNiche()const;
				std::string getMediaType()const;
				std::string getEventName()const;
				int getId()const;
				std::string getCode()const;

			protected:
				void parse(const std::string &payload);
			private:
				std::string msg_;
				int clickType_;
				std::string clickUrl_;
				int clickKey_;
				std::string media_;
				std::string niche_;
				std::string mediaType_;
				std::string eventName_;
				int id_;
				std::string code_;

			};
		}
	}
}
#endif // !ALIBABACLOUD_PROMOTION_MODEL_GETPROMOTIONCLICKDETAILRESULT_H_