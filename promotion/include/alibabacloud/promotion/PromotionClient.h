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

#ifndef ALIBABACLOUD_PROMOTION_PROMOTIONCLIENT_H_
#define ALIBABACLOUD_PROMOTION_PROMOTIONCLIENT_H_

#include <future>
#include <alibabacloud/core/AsyncCallerContext.h>
#include <alibabacloud/core/EndpointProvider.h>
#include <alibabacloud/core/RpcServiceClient.h>
#include "PromotionExport.h"
#include "model/CheckCodeRequest.h"
#include "model/CheckCodeResult.h"
#include "model/ClaimCodeRequest.h"
#include "model/ClaimCodeResult.h"
#include "model/FindCodeRequest.h"
#include "model/FindCodeResult.h"
#include "model/FindLatestUserCodeRequest.h"
#include "model/FindLatestUserCodeResult.h"
#include "model/GetClickDetailRequest.h"
#include "model/GetClickDetailResult.h"
#include "model/GetPromotionClickDetailRequest.h"
#include "model/GetPromotionClickDetailResult.h"
#include "model/SaveCodeCommonUseLogRequest.h"
#include "model/SaveCodeCommonUseLogResult.h"


namespace AlibabaCloud
{
	namespace Promotion
	{
		class ALIBABACLOUD_PROMOTION_EXPORT PromotionClient : public RpcServiceClient
		{
		public:
			typedef Outcome<Error, Model::CheckCodeResult> CheckCodeOutcome;
			typedef std::future<CheckCodeOutcome> CheckCodeOutcomeCallable;
			typedef std::function<void(const PromotionClient*, const Model::CheckCodeRequest&, const CheckCodeOutcome&, const std::shared_ptr<const AsyncCallerContext>&)> CheckCodeAsyncHandler;
			typedef Outcome<Error, Model::ClaimCodeResult> ClaimCodeOutcome;
			typedef std::future<ClaimCodeOutcome> ClaimCodeOutcomeCallable;
			typedef std::function<void(const PromotionClient*, const Model::ClaimCodeRequest&, const ClaimCodeOutcome&, const std::shared_ptr<const AsyncCallerContext>&)> ClaimCodeAsyncHandler;
			typedef Outcome<Error, Model::FindCodeResult> FindCodeOutcome;
			typedef std::future<FindCodeOutcome> FindCodeOutcomeCallable;
			typedef std::function<void(const PromotionClient*, const Model::FindCodeRequest&, const FindCodeOutcome&, const std::shared_ptr<const AsyncCallerContext>&)> FindCodeAsyncHandler;
			typedef Outcome<Error, Model::FindLatestUserCodeResult> FindLatestUserCodeOutcome;
			typedef std::future<FindLatestUserCodeOutcome> FindLatestUserCodeOutcomeCallable;
			typedef std::function<void(const PromotionClient*, const Model::FindLatestUserCodeRequest&, const FindLatestUserCodeOutcome&, const std::shared_ptr<const AsyncCallerContext>&)> FindLatestUserCodeAsyncHandler;
			typedef Outcome<Error, Model::GetClickDetailResult> GetClickDetailOutcome;
			typedef std::future<GetClickDetailOutcome> GetClickDetailOutcomeCallable;
			typedef std::function<void(const PromotionClient*, const Model::GetClickDetailRequest&, const GetClickDetailOutcome&, const std::shared_ptr<const AsyncCallerContext>&)> GetClickDetailAsyncHandler;
			typedef Outcome<Error, Model::GetPromotionClickDetailResult> GetPromotionClickDetailOutcome;
			typedef std::future<GetPromotionClickDetailOutcome> GetPromotionClickDetailOutcomeCallable;
			typedef std::function<void(const PromotionClient*, const Model::GetPromotionClickDetailRequest&, const GetPromotionClickDetailOutcome&, const std::shared_ptr<const AsyncCallerContext>&)> GetPromotionClickDetailAsyncHandler;
			typedef Outcome<Error, Model::SaveCodeCommonUseLogResult> SaveCodeCommonUseLogOutcome;
			typedef std::future<SaveCodeCommonUseLogOutcome> SaveCodeCommonUseLogOutcomeCallable;
			typedef std::function<void(const PromotionClient*, const Model::SaveCodeCommonUseLogRequest&, const SaveCodeCommonUseLogOutcome&, const std::shared_ptr<const AsyncCallerContext>&)> SaveCodeCommonUseLogAsyncHandler;

			PromotionClient(const Credentials &credentials, const ClientConfiguration &configuration);
			PromotionClient(const std::shared_ptr<CredentialsProvider> &credentialsProvider, const ClientConfiguration &configuration);
			PromotionClient(const std::string &accessKeyId, const std::string &accessKeySecret, const ClientConfiguration &configuration);
			~PromotionClient();
			CheckCodeOutcome checkCode(const Model::CheckCodeRequest &request)const;
			void checkCodeAsync(const Model::CheckCodeRequest& request, const CheckCodeAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context = nullptr) const;
			CheckCodeOutcomeCallable checkCodeCallable(const Model::CheckCodeRequest& request) const;
			ClaimCodeOutcome claimCode(const Model::ClaimCodeRequest &request)const;
			void claimCodeAsync(const Model::ClaimCodeRequest& request, const ClaimCodeAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context = nullptr) const;
			ClaimCodeOutcomeCallable claimCodeCallable(const Model::ClaimCodeRequest& request) const;
			FindCodeOutcome findCode(const Model::FindCodeRequest &request)const;
			void findCodeAsync(const Model::FindCodeRequest& request, const FindCodeAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context = nullptr) const;
			FindCodeOutcomeCallable findCodeCallable(const Model::FindCodeRequest& request) const;
			FindLatestUserCodeOutcome findLatestUserCode(const Model::FindLatestUserCodeRequest &request)const;
			void findLatestUserCodeAsync(const Model::FindLatestUserCodeRequest& request, const FindLatestUserCodeAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context = nullptr) const;
			FindLatestUserCodeOutcomeCallable findLatestUserCodeCallable(const Model::FindLatestUserCodeRequest& request) const;
			GetClickDetailOutcome getClickDetail(const Model::GetClickDetailRequest &request)const;
			void getClickDetailAsync(const Model::GetClickDetailRequest& request, const GetClickDetailAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context = nullptr) const;
			GetClickDetailOutcomeCallable getClickDetailCallable(const Model::GetClickDetailRequest& request) const;
			GetPromotionClickDetailOutcome getPromotionClickDetail(const Model::GetPromotionClickDetailRequest &request)const;
			void getPromotionClickDetailAsync(const Model::GetPromotionClickDetailRequest& request, const GetPromotionClickDetailAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context = nullptr) const;
			GetPromotionClickDetailOutcomeCallable getPromotionClickDetailCallable(const Model::GetPromotionClickDetailRequest& request) const;
			SaveCodeCommonUseLogOutcome saveCodeCommonUseLog(const Model::SaveCodeCommonUseLogRequest &request)const;
			void saveCodeCommonUseLogAsync(const Model::SaveCodeCommonUseLogRequest& request, const SaveCodeCommonUseLogAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context = nullptr) const;
			SaveCodeCommonUseLogOutcomeCallable saveCodeCommonUseLogCallable(const Model::SaveCodeCommonUseLogRequest& request) const;
	
		private:
			std::shared_ptr<EndpointProvider> endpointProvider_;
		};
	}
}

#endif // !ALIBABACLOUD_PROMOTION_PROMOTIONCLIENT_H_
