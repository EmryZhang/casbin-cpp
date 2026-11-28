/*
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements. See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership. The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     https://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing,
 * software distributed under the License is distributed on an
 * "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND,
 * either express or implied. See the License for the specific
 * language governing permissions and limitations under the License.
 */

#include <cassert>
#include <set>
#include <string>
#include <vector>

#include <casbin/model/policy_collection.hpp>

int main() {
    const PolicyValues alice = {"alice", "data1", "read"};
    const PolicyValues bob = {"bob", "data2", "write"};
    const std::multiset<PolicyValues> expected = {alice, bob};
    for (auto policies : {PoliciesValues::createWithVector({alice, bob}),
                          PoliciesValues::createWithHashset({alice, bob})}) {
        const auto& const_policies = policies;
        assert(std::multiset<PolicyValues>(policies.begin(), policies.end()) == expected);
        assert(std::multiset<PolicyValues>(const_policies.begin(), const_policies.end()) == expected);
    }
}
