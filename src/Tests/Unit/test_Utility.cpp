//
// Copyright (C) 2016 Red Hat, Inc.
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.
//
// Authors: Daniel Kopecek <dkopecek@redhat.com>
//
#ifdef HAVE_CATCH2_V3
  #include <catch_test_macros.hpp>
#else
  #include <catch.hpp>
#endif
#include <Common/Utility.cpp>
#include <Utility.cpp>

using namespace usbguard;

TEST_CASE("parentPath", "[Utility]")
{
  REQUIRE(parentPath("/a/b/c/d") == "/a/b/c");
  REQUIRE(parentPath("/a/b/c/d/") == "/a/b/c");
  REQUIRE(parentPath("/a/b/c/d//") == "/a/b/c");
  REQUIRE(parentPath("/a/b/c/d///") == "/a/b/c");
  REQUIRE(parentPath("/a/parent/child") == "/a/parent");
  REQUIRE(parentPath("/foo/bar") == "/foo");
  REQUIRE(parentPath("/foo/bar/") == "/foo");
  REQUIRE(parentPath("/foo/bar//") == "/foo");
  REQUIRE(parentPath("/foo") == std::string());
  REQUIRE(parentPath("/foo/") == std::string());
  REQUIRE(parentPath("/") == std::string());
  REQUIRE(parentPath("//") == std::string());
  REQUIRE(parentPath("///") == std::string());
  REQUIRE(parentPath("//foo") == std::string());
  REQUIRE(parentPath("//foo//") == std::string());
  REQUIRE(parentPath("") == std::string());
  REQUIRE(parentPath(std::string()) == std::string());
}

TEST_CASE("unescapeString", "[Utility]")
{
  SECTION("valid input") {
    REQUIRE(Utility::unescapeString("") == std::string());
    REQUIRE(Utility::unescapeString("plain") == "plain");
    REQUIRE(Utility::unescapeString("\\x41") == "A");
    REQUIRE(Utility::unescapeString("a\\x41b") == "aAb");
    REQUIRE(Utility::unescapeString("ab\\x41") == "abA");
    REQUIRE(Utility::unescapeString("\\x41\\x42") == "AB");
    REQUIRE(Utility::unescapeString("\\x4A") == "J");
    REQUIRE(Utility::unescapeString("\\x4a") == "J");
    REQUIRE(Utility::unescapeString("\\x00") == std::string(1, '\0'));
    REQUIRE(Utility::unescapeString("\\xff") == std::string(1, (char)0xff));
    REQUIRE(Utility::unescapeString("\\\"") == "\"");
    REQUIRE(Utility::unescapeString("\\\\") == "\\");
    REQUIRE(Utility::unescapeString("a\\\"b\\\\c") == "a\"b\\c");
  }
  SECTION("escape/unescape roundtrip") {
    std::string raw;

    for (int i = 0; i < 256; ++i) {
      raw.push_back((char)i);
    }

    REQUIRE(Utility::unescapeString(Utility::escapeString(raw)) == raw);
  }
  SECTION("truncated hexadecimal escape") {
    std::string truncated = std::string(64, 'a') + "\\x";
    truncated.shrink_to_fit();
    std::string truncated_digit = std::string(64, 'a') + "\\x4";
    truncated_digit.shrink_to_fit();
    REQUIRE_THROWS(Utility::unescapeString("\\x"));
    REQUIRE_THROWS(Utility::unescapeString("abc\\x"));
    REQUIRE_THROWS(Utility::unescapeString(truncated));
    REQUIRE_THROWS(Utility::unescapeString("\\x4"));
    REQUIRE_THROWS(Utility::unescapeString("abc\\x4"));
    REQUIRE_THROWS(Utility::unescapeString(truncated_digit));
  }
  SECTION("invalid escape") {
    REQUIRE_THROWS(Utility::unescapeString("\\xzz"));
    REQUIRE_THROWS(Utility::unescapeString("\\x4z"));
    REQUIRE_THROWS(Utility::unescapeString("\\xz4"));
    REQUIRE_THROWS(Utility::unescapeString("\\q"));
    REQUIRE_THROWS(Utility::unescapeString("abc\\"));
  }
}

/* vim: set ts=2 sw=2 et */
