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

#include <alibabacloud/promotion/model/CheckCodeResult.h>
#include <json/json.h>

using namespace AlibabaCloud::Promotion;
using namespace AlibabaCloud::Promotion::Model;

CheckCodeResult::CheckCodeResult() :
	ServiceResult()
{}

CheckCodeResult::CheckCodeResult(const std::string &payload) :
	ServiceResult()
{
	parse(payload);
}

CheckCodeResult::~CheckCodeResult()
{}

void CheckCodeResult::parse(const std::string &payload)
{
	Json::Reader reader;
	Json::Value value;
	reader.parse(payload, value);
	setRequestId(value["RequestId"].asString());
	if(!value["msg"].isNull())
		msg_ = value["msg"].asString();
	if(!value["code"].isNull())
		code_ = value["code"].asString();
	if(!value["restrictSingleUser"].isNull())
		restrictSingleUser_ = std::stoi(value["restrictSingleUser"].asString());
	if(!value["effectiveTime"].isNull())
		effectiveTime_ = value["effectiveTime"].asString();
	if(!value["promotionCode"].isNull())
		promotionCode_ = value["promotionCode"].asString();
	if(!value["ownerId"].isNull())
		ownerId_ = std::stol(value["ownerId"].asString());
	if(!value["restrictAllUser"].isNull())
		restrictAllUser_ = std::stoi(value["restrictAllUser"].asString());
	if(!value["activityCode"].isNull())
		activityCode_ = value["activityCode"].asString();
	if(!value["ownerHid"].isNull())
		ownerHid_ = std::stol(value["ownerHid"].asString());
	if(!value["expireTime"].isNull())
		expireTime_ = value["expireTime"].asString();
	if(!value["suitableCrow"].isNull())
		suitableCrow_ = std::stoi(value["suitableCrow"].asString());
	if(!value["niche"].isNull())
		niche_ = std::stoi(value["niche"].asString());
	if(!value["id"].isNull())
		id_ = std::stoi(value["id"].asString());

}

std::string CheckCodeResult::getMsg()const
{
	return msg_;
}

int CheckCodeResult::getRestrictSingleUser()const
{
	return restrictSingleUser_;
}

int CheckCodeResult::getRestrictAllUser()const
{
	return restrictAllUser_;
}

std::string CheckCodeResult::getEffectiveTime()const
{
	return effectiveTime_;
}

std::string CheckCodeResult::getActivityCode()const
{
	return activityCode_;
}

std::string CheckCodeResult::getPromotionCode()const
{
	return promotionCode_;
}

long CheckCodeResult::getOwnerHid()const
{
	return ownerHid_;
}

std::string CheckCodeResult::getCode()const
{
	return code_;
}

int CheckCodeResult::getSuitableCrow()const
{
	return suitableCrow_;
}

long CheckCodeResult::getOwnerId()const
{
	return ownerId_;
}

int CheckCodeResult::getNiche()const
{
	return niche_;
}

int CheckCodeResult::getId()const
{
	return id_;
}

std::string CheckCodeResult::getExpireTime()const
{
	return expireTime_;
}

