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

#include <alibabacloud/promotion/model/SaveCodeCommonUseLogResult.h>
#include <json/json.h>

using namespace AlibabaCloud::Promotion;
using namespace AlibabaCloud::Promotion::Model;

SaveCodeCommonUseLogResult::SaveCodeCommonUseLogResult() :
	ServiceResult()
{}

SaveCodeCommonUseLogResult::SaveCodeCommonUseLogResult(const std::string &payload) :
	ServiceResult()
{
	parse(payload);
}

SaveCodeCommonUseLogResult::~SaveCodeCommonUseLogResult()
{}

void SaveCodeCommonUseLogResult::parse(const std::string &payload)
{
	Json::Reader reader;
	Json::Value value;
	reader.parse(payload, value);
	setRequestId(value["RequestId"].asString());
	if(!value["msg"].isNull())
		msg_ = value["msg"].asString();
	if(!value["code"].isNull())
		code_ = value["code"].asString();
	if(!value["data"].isNull())
		data_ = value["data"].asString() == "true";

}

std::string SaveCodeCommonUseLogResult::getMsg()const
{
	return msg_;
}

bool SaveCodeCommonUseLogResult::getData()const
{
	return data_;
}

std::string SaveCodeCommonUseLogResult::getCode()const
{
	return code_;
}

