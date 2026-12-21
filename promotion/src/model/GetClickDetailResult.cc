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

#include <alibabacloud/promotion/model/GetClickDetailResult.h>
#include <json/json.h>

using namespace AlibabaCloud::Promotion;
using namespace AlibabaCloud::Promotion::Model;

GetClickDetailResult::GetClickDetailResult() :
	ServiceResult()
{}

GetClickDetailResult::GetClickDetailResult(const std::string &payload) :
	ServiceResult()
{
	parse(payload);
}

GetClickDetailResult::~GetClickDetailResult()
{}

void GetClickDetailResult::parse(const std::string &payload)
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
		clickKey_ = value["clickKey"].asString();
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

std::string GetClickDetailResult::getMsg()const
{
	return msg_;
}

int GetClickDetailResult::getClickType()const
{
	return clickType_;
}

std::string GetClickDetailResult::getClickUrl()const
{
	return clickUrl_;
}

std::string GetClickDetailResult::getClickKey()const
{
	return clickKey_;
}

std::string GetClickDetailResult::getMedia()const
{
	return media_;
}

std::string GetClickDetailResult::getNiche()const
{
	return niche_;
}

std::string GetClickDetailResult::getMediaType()const
{
	return mediaType_;
}

std::string GetClickDetailResult::getEventName()const
{
	return eventName_;
}

int GetClickDetailResult::getId()const
{
	return id_;
}

std::string GetClickDetailResult::getCode()const
{
	return code_;
}

