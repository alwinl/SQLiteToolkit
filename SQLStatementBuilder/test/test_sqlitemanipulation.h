/*
 * Copyright 2017 Alwin Leerling <dna.leerling@gmail.com>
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

#ifndef TEST_SQLITEMANIPULATION_H
#define TEST_SQLITEMANIPULATION_H

/**
    @file test_sqlitemanipulation.h Test the CRUD classes

	Classes tested:
		InsertStatement
		SelectStatement
		UpdateStatement
		DeleteStatement
*/

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *
 */
class SQLiteCreateTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteCreateTest );

	CPPUNIT_TEST( NoTableNameTest );
	CPPUNIT_TEST( SimpleTableName );
	CPPUNIT_TEST( TableAndDBName );
	CPPUNIT_TEST( SimpleAssignments );
	CPPUNIT_TEST( SelectAssignment );
	CPPUNIT_TEST( ConflictTest );
	CPPUNIT_TEST( TemporyTest1 );
	CPPUNIT_TEST( TemporyTest2 );

	CPPUNIT_TEST_SUITE_END();

	void NoTableNameTest();
	void SimpleTableName();
	void TableAndDBName();
	void SimpleAssignments();
	void SelectAssignment();
	void ConflictTest();
	void TemporyTest1();
	void TemporyTest2();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *
 */
class SQLiteSingleSourceTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteSingleSourceTest );

	CPPUNIT_TEST( NoTableNameTest );
	CPPUNIT_TEST( SimpleTableNameTest );
	CPPUNIT_TEST( TableNameWithDBTest );
	CPPUNIT_TEST( SelectStmtTest );
	CPPUNIT_TEST( AliasTest );
	CPPUNIT_TEST( IndexTest );
	CPPUNIT_TEST( ClearAliasTest );
	CPPUNIT_TEST( ClearIndexTest );
	CPPUNIT_TEST( Tempory1 );
	CPPUNIT_TEST( Tempory2 );

	CPPUNIT_TEST_SUITE_END();

	void NoTableNameTest();
	void SimpleTableNameTest();
	void TableNameWithDBTest();
	void SelectStmtTest();
	void AliasTest();
	void IndexTest();
	void ClearAliasTest();
	void ClearIndexTest();
	void Tempory1();
	void Tempory2();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *
 */
class SQLiteSingleJoinSourceTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteSingleJoinSourceTest );

	CPPUNIT_TEST( ConstructionTest );
	CPPUNIT_TEST( InnerJoinTest );
	CPPUNIT_TEST( LeftJoinTest );
	CPPUNIT_TEST( OuterJoinTest );
	CPPUNIT_TEST( LeftOuterJoinTest );
	CPPUNIT_TEST( ExpressionConstraint );
	CPPUNIT_TEST( ColumnConstraint );

	CPPUNIT_TEST_SUITE_END();

	void ConstructionTest();
	void InnerJoinTest();
	void LeftJoinTest();
	void OuterJoinTest();
	void LeftOuterJoinTest();
	void ExpressionConstraint();
	void ColumnConstraint();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *
 */
class SQLiteSelectCoreTest : public  CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteSelectCoreTest );

	CPPUNIT_TEST( InvalidConstructionTest );
	CPPUNIT_TEST( SimpleConstructionTest );
	CPPUNIT_TEST( AddResultColumn );
	CPPUNIT_TEST( AddResultColumns );
	CPPUNIT_TEST( AddJoinSource );
	CPPUNIT_TEST( AddJoinSources );
	CPPUNIT_TEST( AddOrderingTerm );
	CPPUNIT_TEST( AddOrderingTerms );
	CPPUNIT_TEST( AddWhereClause );
	CPPUNIT_TEST( AddHavingWithOrderingTermClause );
	CPPUNIT_TEST( AddHavingWithoutOrderingTermClause );

	CPPUNIT_TEST_SUITE_END();

	void SimpleConstructionTest();
	void InvalidConstructionTest();
	void AddResultColumn();
	void AddResultColumns();
	void AddJoinSource();
	void AddJoinSources();
	void AddOrderingTerm();
	void AddOrderingTerms();
	void AddWhereClause();
	void AddHavingWithOrderingTermClause();
	void AddHavingWithoutOrderingTermClause();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *
 */
class SQLiteRetrieveTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteRetrieveTest );

	CPPUNIT_TEST( NoTableNameTest );
	CPPUNIT_TEST( SimpleConstructionTest );
	CPPUNIT_TEST( ExtraSelectCoreTest );
	CPPUNIT_TEST( MultipleSelectCoresTest );
	CPPUNIT_TEST( SingleOrderingTermTest );
	CPPUNIT_TEST( MultipleOrderingTermTest );
	CPPUNIT_TEST( AddLimitTest );
	CPPUNIT_TEST( AddLimitAndOffsetTest );
	CPPUNIT_TEST( TemporyTest );

	CPPUNIT_TEST_SUITE_END();

	void NoTableNameTest();
	void SimpleConstructionTest();
	void ExtraSelectCoreTest();
	void MultipleSelectCoresTest();
	void SingleOrderingTermTest();
	void MultipleOrderingTermTest();
	void AddLimitTest();
	void AddLimitAndOffsetTest();
	void TemporyTest();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *
 */
class SQLiteSimpleSelectTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteSimpleSelectTest );

	CPPUNIT_TEST( NoTableNameTest );
	CPPUNIT_TEST( SimpleConstructionTest );
	CPPUNIT_TEST( TableAliasTest );
	CPPUNIT_TEST( OneColumnTest );
	CPPUNIT_TEST( MultipleColumnTest );
	CPPUNIT_TEST( FilterTest );
	CPPUNIT_TEST( GroupByTest );
	CPPUNIT_TEST( SingleOrderingTermTest );
	CPPUNIT_TEST( MultipleOrderingTermTest );
	CPPUNIT_TEST( AddLimitTest );
	CPPUNIT_TEST( AddLimitAndOffsetTest );
	CPPUNIT_TEST( TemporyTest );

	CPPUNIT_TEST_SUITE_END();

	void NoTableNameTest();
	void SimpleConstructionTest();
	void TableAliasTest();
	void OneColumnTest();
	void MultipleColumnTest();
	void FilterTest();
	void GroupByTest();
	void SingleOrderingTermTest();
	void MultipleOrderingTermTest();
	void AddLimitTest();
	void AddLimitAndOffsetTest();
	void TemporyTest();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *
 */
class SQLiteUpdateTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteUpdateTest );

	CPPUNIT_TEST( NoTableNameTest );
	CPPUNIT_TEST( NoAssignmentsTest );
	CPPUNIT_TEST( TableNameAndSimpleAssignmentsTest );
	CPPUNIT_TEST( TableNameAndStringAssignmentsTest );
	CPPUNIT_TEST( TableNameWithDBNameTest );
	CPPUNIT_TEST( IndexTest );
	CPPUNIT_TEST( ChangeIndexTest );
	CPPUNIT_TEST( ResetIndexTest );
	CPPUNIT_TEST( ConditionTest );
	CPPUNIT_TEST( ResetConditionTest );
	CPPUNIT_TEST( ConflictTest );
	CPPUNIT_TEST( TemporyTest );

	CPPUNIT_TEST_SUITE_END();

	void NoTableNameTest();
	void NoAssignmentsTest();
	void TableNameAndSimpleAssignmentsTest();
	void TableNameAndStringAssignmentsTest();
	void TableNameWithDBNameTest();
	void IndexTest();
	void ChangeIndexTest();
	void ResetIndexTest();
	void ConditionTest();
	void ResetConditionTest();
	void ConflictTest();
	void TemporyTest();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 *
 */
class SQLiteDeleteTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteDeleteTest );

	CPPUNIT_TEST( NoTableNameTest );
	CPPUNIT_TEST( SimpleTest );
	CPPUNIT_TEST( SimpleWithDBNameTest );
	CPPUNIT_TEST( IndexTest );
	CPPUNIT_TEST( ChangeIndexTest );
	CPPUNIT_TEST( ResetIndexTest );
	CPPUNIT_TEST( ConditionTest );
	CPPUNIT_TEST( ResetConditionTest );
	CPPUNIT_TEST( EverythingTest );
	CPPUNIT_TEST( TemporyTest );

	CPPUNIT_TEST_SUITE_END();

	void NoTableNameTest();
	void SimpleTest();
	void SimpleWithDBNameTest();
	void IndexTest();
	void ChangeIndexTest();
	void ResetIndexTest();
	void ConditionTest();
	void ResetConditionTest();
	void EverythingTest();
	void TemporyTest();
};



#endif // TEST_SQLITEMANIPULATION_H
