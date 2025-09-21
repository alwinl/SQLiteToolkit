/*
 * gtest_accesserror.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston,
 * MA 02110-1301, USA.
 */

#include <gtest/gtest.h>

#include "sqliteaccess.h"  // your class header

class SQLiteAccessErrorTest : public ::testing::Test
{
protected:
    // Default test object
    SQLiteAccessError err{42, "database is locked"};

    // Helper to build the expected details string
    std::string expectedDetails(int status, const std::string& message) {
        return "*** Error occurred: " + message + " (code: " + std::to_string(status) + ")";
    }
};

TEST_F(SQLiteAccessErrorTest, ConstructorSetsFields)
{
    EXPECT_EQ(42, err.what());
    EXPECT_EQ(expectedDetails(42, "database is locked"), err.details());
}

TEST_F(SQLiteAccessErrorTest, DetailsFormatsCorrectlyWithDifferentInputs)
{
    SQLiteAccessError err1(0, "ok");
    EXPECT_EQ(expectedDetails(0, "ok"), err1.details());

    SQLiteAccessError err2(-1, "failed");
    EXPECT_EQ(expectedDetails(-1, "failed"), err2.details());

    SQLiteAccessError err3(1234, "");
    EXPECT_EQ(expectedDetails(1234, ""), err3.details());
}

TEST_F(SQLiteAccessErrorTest, ThrowsAndCanBeCaught)
{
    try {
        throw SQLiteAccessError(7, "corrupt");
        FAIL() << "Exception should have been thrown";
    }
    catch( const SQLiteAccessError& e ) {
        EXPECT_EQ(7, e.what());
        EXPECT_EQ(expectedDetails(7, "corrupt"), e.details());
    }
    catch (...) {
        FAIL() << "Unexpected exception type thrown";
    }
}

TEST_F(SQLiteAccessErrorTest, CanBeHandledPolymorphically)
{
    SQLiteAccessError* dynamicErr = new SQLiteAccessError(99, "base test");
    EXPECT_NO_THROW({
        try {
            throw *dynamicErr;
        }
        catch( const SQLiteAccessError& e ) {
            EXPECT_EQ(99, e.what());
            EXPECT_EQ(expectedDetails(99, "base test"), e.details());
        }
    });
    delete dynamicErr;
}
