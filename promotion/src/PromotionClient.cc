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

#include <alibabacloud/promotion/PromotionClient.h>
#include <alibabacloud/core/SimpleCredentialsProvider.h>

using namespace AlibabaCloud;
using namespace AlibabaCloud::Location;
using namespace AlibabaCloud::Promotion;
using namespace AlibabaCloud::Promotion::Model;

namespace
{
	const std::string SERVICE_NAME = "Promotion";
}

PromotionClient::PromotionClient(const Credentials &credentials, const ClientConfiguration &configuration) :
	RpcServiceClient(SERVICE_NAME, std::make_shared<SimpleCredentialsProvider>(credentials), configuration)
{
	auto locationClient = std::make_shared<LocationClient>(credentials, configuration);
	endpointProvider_ = std::make_shared<EndpointProvider>(locationClient, configuration.regionId(), SERVICE_NAME, "hsf������");
}

PromotionClient::PromotionClient(const std::shared_ptr<CredentialsProvider>& credentialsProvider, const ClientConfiguration & configuration) :
	RpcServiceClient(SERVICE_NAME, credentialsProvider, configuration)
{
	auto locationClient = std::make_shared<LocationClient>(credentialsProvider, configuration);
	endpointProvider_ = std::make_shared<EndpointProvider>(locationClient, configuration.regionId(), SERVICE_NAME, "hsf������");
}

PromotionClient::PromotionClient(const std::string & accessKeyId, const std::string & accessKeySecret, const ClientConfiguration & configuration) :
	RpcServiceClient(SERVICE_NAME, std::make_shared<SimpleCredentialsProvider>(accessKeyId, accessKeySecret), configuration)
{
	auto locationClient = std::make_shared<LocationClient>(accessKeyId, accessKeySecret, configuration);
	endpointProvider_ = std::make_shared<EndpointProvider>(locationClient, configuration.regionId(), SERVICE_NAME, "hsf������");
}

PromotionClient::~PromotionClient()
{}

PromotionClient::CheckCodeOutcome PromotionClient::checkCode(const CheckCodeRequest &request) const
{
	auto endpointOutcome = endpointProvider_->getEndpoint();
	if (!endpointOutcome.isSuccess())
		return CheckCodeOutcome(endpointOutcome.error());

	auto outcome = makeRequest(endpointOutcome.result(), request);

	if (outcome.isSuccess())
		return CheckCodeOutcome(CheckCodeResult(outcome.result()));
	else
		return CheckCodeOutcome(outcome.error());
}

void PromotionClient::checkCodeAsync(const CheckCodeRequest& request, const CheckCodeAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context) const
{
	auto fn = [this, request, handler, context]()
	{
		handler(this, request, checkCode(request), context);
	};

	asyncExecute(new Runnable(fn));
}

PromotionClient::CheckCodeOutcomeCallable PromotionClient::checkCodeCallable(const CheckCodeRequest &request) const
{
	auto task = std::make_shared<std::packaged_task<CheckCodeOutcome()>>(
			[this, request]()
			{
			return this->checkCode(request);
			});

	asyncExecute(new Runnable([task]() { (*task)(); }));
	return task->get_future();
}

PromotionClient::ClaimCodeOutcome PromotionClient::claimCode(const ClaimCodeRequest &request) const
{
	auto endpointOutcome = endpointProvider_->getEndpoint();
	if (!endpointOutcome.isSuccess())
		return ClaimCodeOutcome(endpointOutcome.error());

	auto outcome = makeRequest(endpointOutcome.result(), request);

	if (outcome.isSuccess())
		return ClaimCodeOutcome(ClaimCodeResult(outcome.result()));
	else
		return ClaimCodeOutcome(outcome.error());
}

void PromotionClient::claimCodeAsync(const ClaimCodeRequest& request, const ClaimCodeAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context) const
{
	auto fn = [this, request, handler, context]()
	{
		handler(this, request, claimCode(request), context);
	};

	asyncExecute(new Runnable(fn));
}

PromotionClient::ClaimCodeOutcomeCallable PromotionClient::claimCodeCallable(const ClaimCodeRequest &request) const
{
	auto task = std::make_shared<std::packaged_task<ClaimCodeOutcome()>>(
			[this, request]()
			{
			return this->claimCode(request);
			});

	asyncExecute(new Runnable([task]() { (*task)(); }));
	return task->get_future();
}

PromotionClient::FindCodeOutcome PromotionClient::findCode(const FindCodeRequest &request) const
{
	auto endpointOutcome = endpointProvider_->getEndpoint();
	if (!endpointOutcome.isSuccess())
		return FindCodeOutcome(endpointOutcome.error());

	auto outcome = makeRequest(endpointOutcome.result(), request);

	if (outcome.isSuccess())
		return FindCodeOutcome(FindCodeResult(outcome.result()));
	else
		return FindCodeOutcome(outcome.error());
}

void PromotionClient::findCodeAsync(const FindCodeRequest& request, const FindCodeAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context) const
{
	auto fn = [this, request, handler, context]()
	{
		handler(this, request, findCode(request), context);
	};

	asyncExecute(new Runnable(fn));
}

PromotionClient::FindCodeOutcomeCallable PromotionClient::findCodeCallable(const FindCodeRequest &request) const
{
	auto task = std::make_shared<std::packaged_task<FindCodeOutcome()>>(
			[this, request]()
			{
			return this->findCode(request);
			});

	asyncExecute(new Runnable([task]() { (*task)(); }));
	return task->get_future();
}

PromotionClient::FindLatestUserCodeOutcome PromotionClient::findLatestUserCode(const FindLatestUserCodeRequest &request) const
{
	auto endpointOutcome = endpointProvider_->getEndpoint();
	if (!endpointOutcome.isSuccess())
		return FindLatestUserCodeOutcome(endpointOutcome.error());

	auto outcome = makeRequest(endpointOutcome.result(), request);

	if (outcome.isSuccess())
		return FindLatestUserCodeOutcome(FindLatestUserCodeResult(outcome.result()));
	else
		return FindLatestUserCodeOutcome(outcome.error());
}

void PromotionClient::findLatestUserCodeAsync(const FindLatestUserCodeRequest& request, const FindLatestUserCodeAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context) const
{
	auto fn = [this, request, handler, context]()
	{
		handler(this, request, findLatestUserCode(request), context);
	};

	asyncExecute(new Runnable(fn));
}

PromotionClient::FindLatestUserCodeOutcomeCallable PromotionClient::findLatestUserCodeCallable(const FindLatestUserCodeRequest &request) const
{
	auto task = std::make_shared<std::packaged_task<FindLatestUserCodeOutcome()>>(
			[this, request]()
			{
			return this->findLatestUserCode(request);
			});

	asyncExecute(new Runnable([task]() { (*task)(); }));
	return task->get_future();
}

PromotionClient::GetClickDetailOutcome PromotionClient::getClickDetail(const GetClickDetailRequest &request) const
{
	auto endpointOutcome = endpointProvider_->getEndpoint();
	if (!endpointOutcome.isSuccess())
		return GetClickDetailOutcome(endpointOutcome.error());

	auto outcome = makeRequest(endpointOutcome.result(), request);

	if (outcome.isSuccess())
		return GetClickDetailOutcome(GetClickDetailResult(outcome.result()));
	else
		return GetClickDetailOutcome(outcome.error());
}

void PromotionClient::getClickDetailAsync(const GetClickDetailRequest& request, const GetClickDetailAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context) const
{
	auto fn = [this, request, handler, context]()
	{
		handler(this, request, getClickDetail(request), context);
	};

	asyncExecute(new Runnable(fn));
}

PromotionClient::GetClickDetailOutcomeCallable PromotionClient::getClickDetailCallable(const GetClickDetailRequest &request) const
{
	auto task = std::make_shared<std::packaged_task<GetClickDetailOutcome()>>(
			[this, request]()
			{
			return this->getClickDetail(request);
			});

	asyncExecute(new Runnable([task]() { (*task)(); }));
	return task->get_future();
}

PromotionClient::GetPromotionClickDetailOutcome PromotionClient::getPromotionClickDetail(const GetPromotionClickDetailRequest &request) const
{
	auto endpointOutcome = endpointProvider_->getEndpoint();
	if (!endpointOutcome.isSuccess())
		return GetPromotionClickDetailOutcome(endpointOutcome.error());

	auto outcome = makeRequest(endpointOutcome.result(), request);

	if (outcome.isSuccess())
		return GetPromotionClickDetailOutcome(GetPromotionClickDetailResult(outcome.result()));
	else
		return GetPromotionClickDetailOutcome(outcome.error());
}

void PromotionClient::getPromotionClickDetailAsync(const GetPromotionClickDetailRequest& request, const GetPromotionClickDetailAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context) const
{
	auto fn = [this, request, handler, context]()
	{
		handler(this, request, getPromotionClickDetail(request), context);
	};

	asyncExecute(new Runnable(fn));
}

PromotionClient::GetPromotionClickDetailOutcomeCallable PromotionClient::getPromotionClickDetailCallable(const GetPromotionClickDetailRequest &request) const
{
	auto task = std::make_shared<std::packaged_task<GetPromotionClickDetailOutcome()>>(
			[this, request]()
			{
			return this->getPromotionClickDetail(request);
			});

	asyncExecute(new Runnable([task]() { (*task)(); }));
	return task->get_future();
}

PromotionClient::SaveCodeCommonUseLogOutcome PromotionClient::saveCodeCommonUseLog(const SaveCodeCommonUseLogRequest &request) const
{
	auto endpointOutcome = endpointProvider_->getEndpoint();
	if (!endpointOutcome.isSuccess())
		return SaveCodeCommonUseLogOutcome(endpointOutcome.error());

	auto outcome = makeRequest(endpointOutcome.result(), request);

	if (outcome.isSuccess())
		return SaveCodeCommonUseLogOutcome(SaveCodeCommonUseLogResult(outcome.result()));
	else
		return SaveCodeCommonUseLogOutcome(outcome.error());
}

void PromotionClient::saveCodeCommonUseLogAsync(const SaveCodeCommonUseLogRequest& request, const SaveCodeCommonUseLogAsyncHandler& handler, const std::shared_ptr<const AsyncCallerContext>& context) const
{
	auto fn = [this, request, handler, context]()
	{
		handler(this, request, saveCodeCommonUseLog(request), context);
	};

	asyncExecute(new Runnable(fn));
}

PromotionClient::SaveCodeCommonUseLogOutcomeCallable PromotionClient::saveCodeCommonUseLogCallable(const SaveCodeCommonUseLogRequest &request) const
{
	auto task = std::make_shared<std::packaged_task<SaveCodeCommonUseLogOutcome()>>(
			[this, request]()
			{
			return this->saveCodeCommonUseLog(request);
			});

	asyncExecute(new Runnable([task]() { (*task)(); }));
	return task->get_future();
}

