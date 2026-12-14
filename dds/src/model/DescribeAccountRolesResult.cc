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

#include <alibabacloud/dds/model/DescribeAccountRolesResult.h>
#include <json/json.h>

using namespace AlibabaCloud::Dds;
using namespace AlibabaCloud::Dds::Model;

DescribeAccountRolesResult::DescribeAccountRolesResult() :
	ServiceResult()
{}

DescribeAccountRolesResult::DescribeAccountRolesResult(const std::string &payload) :
	ServiceResult()
{
	parse(payload);
}

DescribeAccountRolesResult::~DescribeAccountRolesResult()
{}

void DescribeAccountRolesResult::parse(const std::string &payload)
{
	Json::Reader reader;
	Json::Value value;
	reader.parse(payload, value);
	setRequestId(value["RequestId"].asString());
	auto allRolesNode = value["Roles"]["Role"];
	for (auto valueRolesRole : allRolesNode)
	{
		Role rolesObject;
		if(!valueRolesRole["Role"].isNull())
			rolesObject.role = valueRolesRole["Role"].asString();
		if(!valueRolesRole["DBName"].isNull())
			rolesObject.dBName = valueRolesRole["DBName"].asString();
		roles_.push_back(rolesObject);
	}

}

std::vector<DescribeAccountRolesResult::Role> DescribeAccountRolesResult::getRoles()const
{
	return roles_;
}

