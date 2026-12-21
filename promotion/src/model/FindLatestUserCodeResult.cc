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

#include <alibabacloud/promotion/model/FindLatestUserCodeResult.h>
#include <json/json.h>

using namespace AlibabaCloud::Promotion;
using namespace AlibabaCloud::Promotion::Model;

FindLatestUserCodeResult::FindLatestUserCodeResult() :
	ServiceResult()
{}

FindLatestUserCodeResult::FindLatestUserCodeResult(const std::string &payload) :
	ServiceResult()
{
	parse(payload);
}

FindLatestUserCodeResult::~FindLatestUserCodeResult()
{}

void FindLatestUserCodeResult::parse(const std::string &payload)
{
	Json::Reader reader;
	Json::Value value;
	reader.parse(payload, value);
	setRequestId(value["RequestId"].asString());
	auto alldataNode = value["data"]["PromotionCode"];
	for (auto valuedataPromotionCode : alldataNode)
	{
		PromotionCode dataObject;
		if(!valuedataPromotionCode["activityCode"].isNull())
			dataObject.activityCode = valuedataPromotionCode["activityCode"].asString();
		if(!valuedataPromotionCode["restrictAllUser"].isNull())
			dataObject.restrictAllUser = std::stoi(valuedataPromotionCode["restrictAllUser"].asString());
		if(!valuedataPromotionCode["ownerHid"].isNull())
			dataObject.ownerHid = std::stol(valuedataPromotionCode["ownerHid"].asString());
		if(!valuedataPromotionCode["expireTime"].isNull())
			dataObject.expireTime = valuedataPromotionCode["expireTime"].asString();
		if(!valuedataPromotionCode["restrictSingleUser"].isNull())
			dataObject.restrictSingleUser = std::stoi(valuedataPromotionCode["restrictSingleUser"].asString());
		if(!valuedataPromotionCode["effectiveTime"].isNull())
			dataObject.effectiveTime = valuedataPromotionCode["effectiveTime"].asString();
		if(!valuedataPromotionCode["promotionCode"].isNull())
			dataObject.promotionCode = valuedataPromotionCode["promotionCode"].asString();
		if(!valuedataPromotionCode["niche"].isNull())
			dataObject.niche = std::stoi(valuedataPromotionCode["niche"].asString());
		if(!valuedataPromotionCode["suitableCrow"].isNull())
			dataObject.suitableCrow = std::stoi(valuedataPromotionCode["suitableCrow"].asString());
		if(!valuedataPromotionCode["id"].isNull())
			dataObject.id = std::stoi(valuedataPromotionCode["id"].asString());
		if(!valuedataPromotionCode["ownerId"].isNull())
			dataObject.ownerId = std::stol(valuedataPromotionCode["ownerId"].asString());
		data_.push_back(dataObject);
	}
	if(!value["msg"].isNull())
		msg_ = value["msg"].asString();
	if(!value["code"].isNull())
		code_ = value["code"].asString();

}

std::string FindLatestUserCodeResult::getMsg()const
{
	return msg_;
}

std::vector<FindLatestUserCodeResult::PromotionCode> FindLatestUserCodeResult::getdata()const
{
	return data_;
}

std::string FindLatestUserCodeResult::getCode()const
{
	return code_;
}

