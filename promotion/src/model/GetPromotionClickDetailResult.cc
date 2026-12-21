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

#include <alibabacloud/promotion/model/GetPromotionClickDetailResult.h>
#include <json/json.h>

using namespace AlibabaCloud::Promotion;
using namespace AlibabaCloud::Promotion::Model;

GetPromotionClickDetailResult::GetPromotionClickDetailResult() :
	ServiceResult()
{}

GetPromotionClickDetailResult::GetPromotionClickDetailResult(const std::string &payload) :
	ServiceResult()
{
	parse(payload);
}

GetPromotionClickDetailResult::~GetPromotionClickDetailResult()
{}

void GetPromotionClickDetailResult::parse(const std::string &payload)
{
	Json::Reader reader;
	Json::Value value;
	reader.parse(payload, value);
	setRequestId(value["RequestId"].asString());
	if(!value["msg"].isNull())
		msg_ = value["msg"].asString();
	if(!value["clickUrl"].isNull())
		clickUrl_ = value["clickUrl"].asString();
	if(!value["clickKey"].isNull())
		clickKey_ = std::stoi(value["clickKey"].asString());
	if(!value["code"].isNull())
		code_ = value["code"].asString();
	if(!value["eventName"].isNull())
		eventName_ = value["eventName"].asString();
	if(!value["niche"].isNull())
		niche_ = value["niche"].asString();
	if(!value["mediaType"].isNull())
		mediaType_ = value["mediaType"].asString();
	if(!value["media"].isNull())
		media_ = value["media"].asString();
	if(!value["id"].isNull())
		id_ = std::stoi(value["id"].asString());
	if(!value["clickType"].isNull())
		clickType_ = std::stoi(value["clickType"].asString());

}

std::string GetPromotionClickDetailResult::getMsg()const
{
	return msg_;
}

int GetPromotionClickDetailResult::getClickType()const
{
	return clickType_;
}

std::string GetPromotionClickDetailResult::getClickUrl()const
{
	return clickUrl_;
}

int GetPromotionClickDetailResult::getClickKey()const
{
	return clickKey_;
}

std::string GetPromotionClickDetailResult::getMedia()const
{
	return media_;
}

std::string GetPromotionClickDetailResult::getNiche()const
{
	return niche_;
}

std::string GetPromotionClickDetailResult::getMediaType()const
{
	return mediaType_;
}

std::string GetPromotionClickDetailResult::getEventName()const
{
	return eventName_;
}

int GetPromotionClickDetailResult::getId()const
{
	return id_;
}

std::string GetPromotionClickDetailResult::getCode()const
{
	return code_;
}

