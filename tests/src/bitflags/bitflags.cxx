/**
 * Copyright (C) 2026 Brandon Zorn <brandonzorn@cock.li>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include <cstdint>

#include <doctest/doctest.h>

#include "bitflags/bitflags.hxx"
#include "bitflags/glaze.hxx"

enum class u8_flags : std::uint8_t
{
    flag1 = 1 << 0,
    flag2 = 1 << 1,
    flag3 = 1 << 2,
};

enum class i8_flags : std::int8_t
{
    flag1 = 1 << 0,
    flag2 = 1 << 1,
    flag3 = 1 << 2,
};

enum class u16_flags : std::uint16_t
{
    flag1 = 1 << 0,
    flag2 = 1 << 1,
    flag3 = 1 << 2,
};

enum class i16_flags : std::int16_t
{
    flag1 = 1 << 0,
    flag2 = 1 << 1,
    flag3 = 1 << 2,
};

enum class u32_flags : std::uint32_t
{
    flag1 = 1 << 0,
    flag2 = 1 << 1,
    flag3 = 1 << 2,
};

enum class i32_flags : std::int32_t
{
    flag1 = 1 << 0,
    flag2 = 1 << 1,
    flag3 = 1 << 2,
};

enum class u64_flags : std::uint64_t
{
    flag1 = 1 << 0,
    flag2 = 1 << 1,
    flag3 = 1 << 2,
};

enum class i64_flags : std::int64_t
{
    flag1 = 1 << 0,
    flag2 = 1 << 1,
    flag3 = 1 << 2,
};

TEST_SUITE("bit_flags tests")
{
    TEST_CASE_TEMPLATE("bit_flags",
                       TestType,
                       u8_flags,
                       i8_flags,
                       u16_flags,
                       i16_flags,
                       u32_flags,
                       i32_flags,
                       u64_flags,
                       i64_flags)
    {
        static_assert(std::is_enum_v<TestType>);

        using flags_t = bit_flags<TestType>;
        // using underlying_type = std::underlying_type_t<TestType>;

        SUBCASE("constructor")
        {
            {
                flags_t f1{};
                CHECK_FALSE(f1);
                CHECK(f1.data() == 0);
            }

            {
                flags_t f1{TestType::flag1};
                CHECK(f1);
                CHECK(f1.is_set(TestType::flag1));
                CHECK_FALSE(f1.is_set(TestType::flag2));
            }

            {
                flags_t f1{TestType::flag1, TestType::flag3};
                CHECK(f1.is_set(TestType::flag1));
                CHECK_FALSE(f1.is_set(TestType::flag2));
                CHECK(f1.is_set(TestType::flag3));
            }
        }

        SUBCASE("create")
        {
            auto f1 = flags_t{TestType::flag1, TestType::flag2};
            CHECK(f1.is_set(TestType::flag1));
            CHECK(f1.is_set(TestType::flag2));
            CHECK_FALSE(f1.is_set(TestType::flag3));

            auto f2 =
                flags_t{std::to_underlying(TestType::flag2) | std::to_underlying(TestType::flag3)};
            CHECK_FALSE(f2.is_set(TestType::flag1));
            CHECK(f2.is_set(TestType::flag2));
            CHECK(f2.is_set(TestType::flag3));
        }

        SUBCASE("set, unset, clear")
        {
            flags_t f1{};

            f1.set(TestType::flag1);
            CHECK(f1.is_set(TestType::flag1));

            f1.set(TestType::flag2);
            CHECK(f1.is_set(TestType::flag1));
            CHECK(f1.is_set(TestType::flag2));

            f1.unset(TestType::flag1);
            CHECK_FALSE(f1.is_set(TestType::flag1));
            CHECK(f1.is_set(TestType::flag2));

            f1.clear();
            CHECK_FALSE(f1);
            CHECK(f1.data() == 0);
        }

        SUBCASE("set, unset, chained")
        {
            flags_t f1{};

            f1.set(TestType::flag1).set(TestType::flag2).set(TestType::flag3);
            CHECK(f1.is_set(TestType::flag1));
            CHECK(f1.is_set(TestType::flag2));
            CHECK(f1.is_set(TestType::flag3));

            f1.unset(TestType::flag1).unset(TestType::flag2).unset(TestType::flag3);
            CHECK_FALSE(f1.is_set(TestType::flag1));
            CHECK_FALSE(f1.is_set(TestType::flag2));
            CHECK_FALSE(f1.is_set(TestType::flag3));

            CHECK_FALSE(f1);
            CHECK(f1.data() == 0);
        }

        SUBCASE("operators")
        {
            flags_t f1{TestType::flag1};
            flags_t f2{TestType::flag2};

            // OR
            auto r1 = f1 | f2;
            CHECK(r1.is_set(TestType::flag1));
            CHECK(r1.is_set(TestType::flag2));

            auto r2 = f1 | TestType::flag3;
            CHECK(r2.is_set(TestType::flag1));
            CHECK(r2.is_set(TestType::flag3));

            // AND
            auto r3 = r1 & f1;
            CHECK(r3.is_set(TestType::flag1));
            CHECK_FALSE(r3.is_set(TestType::flag2));

            // XOR
            auto r4 = r1 ^ f1;
            CHECK_FALSE(r4.is_set(TestType::flag1));
            CHECK(r4.is_set(TestType::flag2));
        }

        SUBCASE("compound assignment operators")
        {
            flags_t f1{TestType::flag1};

            // OR
            f1 |= TestType::flag2;
            CHECK(f1.is_set(TestType::flag1));
            CHECK(f1.is_set(TestType::flag2));

            // AND
            f1 &= TestType::flag1;
            CHECK(f1.is_set(TestType::flag1));
            CHECK_FALSE(f1.is_set(TestType::flag2));

            // XOR
            f1 ^= TestType::flag1;
            CHECK_FALSE(f1.is_set(TestType::flag1));
        }

        SUBCASE("comparison operators")
        {
            flags_t f1{TestType::flag1, TestType::flag2};
            flags_t f2{TestType::flag1, TestType::flag2};
            flags_t f3{TestType::flag3};

            CHECK(f1 == f2);
            CHECK(f1 != f3);
        }

        SUBCASE("switch compile test")
        {
            flags_t f1{TestType::flag1, TestType::flag3};

            switch (f1.unwrap())
            {
                case TestType::flag1:
                    break;
                case TestType::flag2:
                    break;
                case TestType::flag3:
                    break;
            }
        }

        SUBCASE("glaze")
        {
            auto original = flags_t{TestType::flag1, TestType::flag3};

            std::string buffer{};
            auto write_ctx = glz::write_json(original, buffer);
            CHECK_FALSE(write_ctx);

            flags_t parsed{};
            auto read_ctx = glz::read_json(parsed, buffer);
            CHECK_FALSE(read_ctx);

            CHECK(parsed == original);
            CHECK(parsed.is_set(TestType::flag1));
            CHECK_FALSE(parsed.is_set(TestType::flag2));
            CHECK(parsed.is_set(TestType::flag3));
        }
    }
}
