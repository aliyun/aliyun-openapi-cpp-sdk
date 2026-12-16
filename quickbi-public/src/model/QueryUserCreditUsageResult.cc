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

#include <alibabacloud/quickbi-public/model/QueryUserCreditUsageResult.h>
#include <json/json.h>

using namespace AlibabaCloud::Quickbi_public;
using namespace AlibabaCloud::Quickbi_public::Model;

QueryUserCreditUsageResult::QueryUserCreditUsageResult() :
	ServiceResult()
{}

QueryUserCreditUsageResult::QueryUserCreditUsageResult(const std::string &payload) :
	ServiceResult()
{
	parse(payload);
}

QueryUserCreditUsageResult::~QueryUserCreditUsageResult()
{}

void QueryUserCreditUsageResult::parse(const std::string &payload)
{
	Json::Reader reader;
	Json::Value value;
	reader.parse(payload, value);
	setRequestId(value["RequestId"].asString());
	auto resultNode = value["Result"];
	if(!resultNode["HasMore"].isNull())
		result_.hasMore = resultNode["HasMore"].asString() == "true";
	if(!resultNode["PageNum"].isNull())
		result_.pageNum = std::stoi(resultNode["PageNum"].asString());
	if(!resultNode["PageSize"].isNull())
		result_.pageSize = std::stoi(resultNode["PageSize"].asString());
	if(!resultNode["Total"].isNull())
		result_.total = std::stol(resultNode["Total"].asString());
	auto allRecordsNode = resultNode["Records"]["RecordsItem"];
	for (auto resultNodeRecordsRecordsItem : allRecordsNode)
	{
		Result::RecordsItem recordsItemObject;
		if(!resultNodeRecordsRecordsItem["RemainingCredit"].isNull())
			recordsItemObject.remainingCredit = resultNodeRecordsRecordsItem["RemainingCredit"].asString();
		if(!resultNodeRecordsRecordsItem["ConsumeProgress"].isNull())
			recordsItemObject.consumeProgress = resultNodeRecordsRecordsItem["ConsumeProgress"].asString();
		if(!resultNodeRecordsRecordsItem["UserId"].isNull())
			recordsItemObject.userId = resultNodeRecordsRecordsItem["UserId"].asString();
		if(!resultNodeRecordsRecordsItem["Nick"].isNull())
			recordsItemObject.nick = resultNodeRecordsRecordsItem["Nick"].asString();
		if(!resultNodeRecordsRecordsItem["UsedCredit"].isNull())
			recordsItemObject.usedCredit = resultNodeRecordsRecordsItem["UsedCredit"].asString();
		if(!resultNodeRecordsRecordsItem["YunAccount"].isNull())
			recordsItemObject.yunAccount = resultNodeRecordsRecordsItem["YunAccount"].asString();
		if(!resultNodeRecordsRecordsItem["CreditLimit"].isNull())
			recordsItemObject.creditLimit = resultNodeRecordsRecordsItem["CreditLimit"].asString();
		result_.records.push_back(recordsItemObject);
	}
	if(!value["Success"].isNull())
		success_ = value["Success"].asString() == "true";

}

bool QueryUserCreditUsageResult::getSuccess()const
{
	return success_;
}

QueryUserCreditUsageResult::Result QueryUserCreditUsageResult::getResult()const
{
	return result_;
}

