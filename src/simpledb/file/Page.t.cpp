#include "Page.hpp"

#include <catch2/catch_test_macros.hpp>

#include <stdexcept>
#include <vector>

TEST_CASE("Page", "[page]") {
    simpledb::file::Page page(100);
    REQUIRE(page.contents()->size() == 100);

    page.setInt(0, 100);
    REQUIRE(page.getInt(0) == 100);

    page.setInt(1, 200);
    REQUIRE(page.getInt(1) == 200);
    
}
TEST_CASE("Page rejects values that do not fit", "[page]") {
    using simpledb::file::Page;
    Page page(16);

    // A string or byte array takes four bytes for its length plus its data.
    page.setString(0, "twelve chars");
    REQUIRE(page.getString(0) == "twelve chars");
    REQUIRE_THROWS_AS(page.setString(0, "thirteen char"), std::out_of_range);
    REQUIRE_THROWS_AS(page.setString(4, "twelve chars"), std::out_of_range);
    REQUIRE_THROWS_AS(page.setString(13, ""), std::out_of_range);

    std::vector<char> bytes(13, 'x');
    REQUIRE_THROWS_AS(page.setBytes(0, bytes), std::out_of_range);

    REQUIRE_THROWS_AS(page.setInt(13, 1), std::out_of_range);
    REQUIRE_THROWS_AS(page.setInt(-1, 1), std::out_of_range);
    REQUIRE_THROWS_AS(page.getInt(-1), std::out_of_range);

    // A stored length that runs past the page is not trusted.
    page.setInt(8, 1000);
    REQUIRE_THROWS_AS(page.getString(8), std::out_of_range);
    REQUIRE_THROWS_AS(page.getBytes(8), std::out_of_range);
    page.setInt(8, -5);
    REQUIRE_THROWS_AS(page.getString(8), std::out_of_range);
}
