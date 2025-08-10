/*
Resembla
https://github.com/tuem/resembla

Copyright 2017 Takashi Uemura

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/

#include <iostream>

#include "Catch/catch.hpp"

#include "string_util.hpp"

#include "measure/romaji_mismatch_cost.hpp"

using namespace resembla;

void test_romaji_mismatch_cost(const wchar_t a, const wchar_t b,
        std::string letter_similarity_file_path, double case_mismatch_cost,
        double correct)
{
    init_locale();
    RomajiMismatchCost cost(letter_similarity_file_path, case_mismatch_cost);
    double answer = cost(a, b);
#ifdef DEBUG
    std::wcerr << L"romaji_mismatch_cost: " << L"cost('" << a << L"','" << b << L"')=" << answer << std::endl;
#endif
    CHECK(answer == Approx(correct));
}

TEST_CASE( "check romaji_mismatch_cost with typical weight settings", "[language]" ) {
    test_romaji_mismatch_cost(L'A', L'I', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 1L);
    test_romaji_mismatch_cost(L'U', L'e', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 1L);
    test_romaji_mismatch_cost(L'o', L'O', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.1L);
    test_romaji_mismatch_cost(L'K', L'S', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 1L);
    test_romaji_mismatch_cost(L'D', L'd', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.1L);
    test_romaji_mismatch_cost(L'B', L'V', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.2L);
    test_romaji_mismatch_cost(L'c', L'k', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.1L);
    test_romaji_mismatch_cost(L'c', L'Q', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.2L);
    test_romaji_mismatch_cost(L'K', L'q', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.2L);
    test_romaji_mismatch_cost(L's', L'c', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.3L);
    test_romaji_mismatch_cost(L'f', L'h', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.1L);
    test_romaji_mismatch_cost(L'l', L'r', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.2L);
    test_romaji_mismatch_cost(L'j', L'z', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.1L);
    test_romaji_mismatch_cost(L'x', L'z', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.1L);
    test_romaji_mismatch_cost(L'a', L'-', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.2L);
    test_romaji_mismatch_cost(L'-', L'i', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.2L);
    test_romaji_mismatch_cost(L'u', L'-', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.2L);
    test_romaji_mismatch_cost(L'-', L'e', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.2L);
    test_romaji_mismatch_cost(L'o', L'-', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0.2L);
}

TEST_CASE( "check romaji_mismatch_cost when input letters are the same", "[language]" ) {
    test_romaji_mismatch_cost(L'A', L'A', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0L);
    test_romaji_mismatch_cost(L'i', L'i', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0L);
    test_romaji_mismatch_cost(L'K', L'K', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0L);
    test_romaji_mismatch_cost(L'z', L'z', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0L);
    test_romaji_mismatch_cost(L'0', L'0', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0L);
    test_romaji_mismatch_cost(L'あ', L'あ', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0L);
    test_romaji_mismatch_cost(L'宛', L'宛', "../example/conf/romaji_mismatch_cost.tsv", 0.1L, 0L);
}
