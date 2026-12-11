#include "catch.hpp"

#include "vector_impl.h"

#include <sstream>
#include <type_traits>
#include <vector>

void Check(const Vector& actual, const std::vector<int>& expected) {
    REQUIRE(actual.Size() == expected.size());
    for (size_t i = 0; i < actual.Size(); ++i) {
        REQUIRE(actual[i] == expected[i]);
    }
}


TEST_CASE("Fool", "[vector]") {
    INFO("Don't use std::vector, cheater!")
    STATIC_REQUIRE_FALSE(std::is_same_v<std::vector<int>, Vector>);
    STATIC_REQUIRE_FALSE(std::is_base_of_v<std::vector<int>, Vector>);
}


TEST_CASE("Vector has constructors", "[vector]") {
    {
        INFO("default ctor");
        Vector re_;
        REQUIRE(re_.Size() == 0u);
    }
    {
        INFO("initializet_list ctor");
        Vector re_{1, 2, 3, 4};
        Check(re_, std::vector<int>{1, 2, 3, 4});
    }
    {
        INFO("size ctor");
        Vector re_(5);
        Check(re_, std::vector<int>(5));
    }
}

TEST_CASE("Basic methods", "[vector]") {
    Vector re_{1, 3, 5};
    REQUIRE(re_.Capacity() == 3u);
    Check(re_, std::vector<int>{1, 3, 5});

    re_.PopBack();
    Check(re_, std::vector<int>{1, 3});
    re_.Clear();
    REQUIRE(re_.Capacity() == 3u);
    Check(re_, std::vector<int>());

    re_.PushBack(6);
    Check(re_, std::vector<int>{6});

    Vector b{3, 4};
    re_.Swap(b);
    Check(re_, std::vector<int>{3, 4});
    Check(b, std::vector<int>{6});
}

TEST_CASE("Access with []", "[vector]") {
    const Vector re_{1, 2, 3};
    REQUIRE(re_[0] == 1);
    REQUIRE(re_.operator[](1) == 2);
    REQUIRE(re_[2] == 3);
    Check(re_, std::vector<int>{1, 2, 3});
}

TEST_CASE("Modifications with []", "[vector]") {
    Vector re_{3, 7, 8};
    re_[0] = 1;
    re_.operator[](1) = 2;
    re_[2] = 3;
    Check(re_, std::vector<int>{1, 2, 3});
}

TEST_CASE("At method", "[vector]") {
    Vector re_{1, 2, 5};
    REQUIRE(re_.At(1) == 2);
    REQUIRE_THROWS_AS(re_.At(3), std::out_of_range);
    REQUIRE_THROWS_AS(re_.At(10), std::out_of_range);
    re_.At(2) = 3;
    Check(re_, std::vector<int>{1, 2, 3});

    const Vector b{1, 2, 3, 4, 5};
    REQUIRE_THROWS_AS(b.At(10), std::out_of_range);
    REQUIRE(b.At(0) == 1);
    REQUIRE(b.At(1) == 2);
    REQUIRE(b.At(2) == 3);
    REQUIRE(b.At(3) == 4);
    Check(b, std::vector<int>{1, 2, 3, 4, 5});
}

TEST_CASE("Reallocations", "[vector]") {
    const int steps = 16;
    Vector actual;
    for (int step = 0; step <= steps; ++step) {
        std::vector<int> expected;
        for (int i = 0; i <= (1 << step); ++i) {
            actual.PushBack(i);
            expected.push_back(i);
        }
        Check(actual, expected);
        REQUIRE(actual.Capacity() == (1u << (step + 1)));
        actual.Clear();
    }
}

TEST_CASE("Reserve", "[vector]") {
    Vector re_;
    re_.Reserve(5);
    REQUIRE(re_.Size() == 0u);
    REQUIRE(re_.Capacity() == 5u);

    for (int i = 0; i < 5; ++i) {
        re_.PushBack(i);
    }

    REQUIRE(re_.Capacity() == 5u);
    re_.PushBack(4);
    REQUIRE(re_.Capacity() == 10u);
    re_.Reserve(3);
    REQUIRE(re_.Capacity() == 10u);
    re_.Clear();
    REQUIRE(re_.Size() == 0u);
    REQUIRE(re_.Capacity() == 10u);
}

TEST_CASE("Copy correctness", "[vector]") {
    Vector re_;
    Vector b(re_);
    b.PushBack(1);
    Check(re_, std::vector<int>());
    Check(b, std::vector<int>{1});

    b = b;
    Check(b, std::vector<int>{1});
    re_ = b;
    Check(re_, std::vector<int>{1});

    b = re_;
    Check(b, std::vector<int>{1});
    Vector c(b);
    Check(c, std::vector<int>{1});

    Vector d{3, 4, 5};
    Vector e(d);
    Check(e, std::vector<int>{3, 4, 5});
    d.Swap(c);
    Check(e, std::vector<int>{3, 4, 5});
    Check(d, std::vector<int>{1});
    Check(c, std::vector<int>{3, 4, 5});
}

TEST_CASE("Output", "[vector]") {
    {
        INFO("Emty vector output");
        Vector v;
        std::stringstream ss;
        ss << v;
        REQUIRE(ss.str() == "[]");
    }

    {
        INFO("Vector output");
        Vector v{1, 2, 3, 4, 5, 6};
        std::stringstream ss;
        ss << v;
        REQUIRE(ss.str() == "[1, 2, 3, 4, 5, 6]");
    }
}
