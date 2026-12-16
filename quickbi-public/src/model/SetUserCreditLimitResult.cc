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

#include <alibabacloud/quickbi-public/model/SetUserCreditLimitResult.h>
#include <json/json.h>

using namespace AlibabaCloud::Quickbi_public;
using namespace AlibabaCloud::Quickbi_public::Model;

SetUserCreditLimitResult::SetUserCreditLimitResult() :
	ServiceResult()
{}

SetUserCreditLimitResult::SetUserCreditLimitResult(const std::string &payload) :
	ServiceResult()
{
	parse(payload);
}

SetUserCreditLimitResult::~SetUserCreditLimitResult()
{}

void SetUserCreditLimitResult::parse(const std::string &payload)
{
	Json::Reader reader;
	Json::Value value;
	reader.parse(payload, value);
	setRequestId(value["RequestId"].asString());
	auto resultNode = value["Result"];
	if(!resultNode["SuccessCount"].isNull())
		result_.successCount = std::stoi(resultNode["SuccessCount"].asString());
	auto allFailedListNode = resultNode["FailedList"]["FailedListItem"];
	for (auto resultNodeFailedListFailedListItem : allFailedListNode)
	{
		Result::FailedListItem failedListItemObject;
		if(!resultNodeFailedListFailedListItem["UserId"].isNull())
			failedListItemObject.userId = resultNodeFailedListFailedListItem["UserId"].asString();
		if(!resultNodeFailedListFailedListItem["Nick"].isNull())
			failedListItemObject.nick = resultNodeFailedListFailedListItem["Nick"].asString();
		if(!resultNodeFailedListFailedListItem["FailReason"].isNull())
			failedListItemObject.failReason = resultNodeFailedListFailedListItem["FailReason"].asString();
		result_.failedList.push_back(failedListItemObject);
	}
	if(!value["Success"].isNull())
		success_ = value["Success"].asString() == "true";

}

bool SetUserCreditLimitResult::getSuccess()const
{
	return success_;
}

SetUserCreditLimitResult::Result SetUserCreditLimitResult::getResult()const
{
	return result_;
}

