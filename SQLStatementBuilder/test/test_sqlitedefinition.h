/*
 * Copyright 2019 Alwin Leerling <dna.leerling@gmail.com>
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

#ifndef TEST_SQLITEDEFINITION_H
#define TEST_SQLITEDEFINITION_H

/**
    @file test_sqlitedefinition.h Test the DDF Statament classes

	Classes tested:
		CreateTableStatement
		CreateIndexStatement
		CreateViewStatement
		CreateTriggerStatement
		DropStatement
		TransactionStatement
*/

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 */
class SQLiteCreateTableTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteCreateTableTest );

	CPPUNIT_TEST_SUITE_END();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 */
class SQLiteCreateIndexStatementTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteCreateIndexStatementTest );

	CPPUNIT_TEST_SUITE_END();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 */
class SQLiteCreateViewStatementTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteCreateViewStatementTest );

	CPPUNIT_TEST_SUITE_END();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 */
class SQLiteCreateTriggerStatementTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteCreateTriggerStatementTest );

	CPPUNIT_TEST_SUITE_END();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 */
class SQLiteDropStatementTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteDropStatementTest );

	CPPUNIT_TEST( NoTableNameTest );
	CPPUNIT_TEST( SimpleTableTest );
	CPPUNIT_TEST( SimpleIndexTest );
	CPPUNIT_TEST( SimpleTriggerTest );
	CPPUNIT_TEST( SimpleViewTest );
	CPPUNIT_TEST( DatabaseNameTest );
	CPPUNIT_TEST( IfExistTest );
	CPPUNIT_TEST( IfNotExistTest );

	CPPUNIT_TEST_SUITE_END();

	void NoTableNameTest();
	void SimpleTableTest();
	void SimpleIndexTest();
	void SimpleTriggerTest();
	void SimpleViewTest();
	void DatabaseNameTest();
	void IfExistTest();
	void IfNotExistTest();
};

/**------------------------------------------------------------------------------------------------
 * \brief
 *
 */
class SQLiteTransactionStatementTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( SQLiteTransactionStatementTest );

	CPPUNIT_TEST( BeginTransactionTest );
	CPPUNIT_TEST( BeginImediateTransactionTest );
	CPPUNIT_TEST( BeginDeferedTransactionTest );
	CPPUNIT_TEST( BeginExclusiveTransactionTest );
	CPPUNIT_TEST( CommitTransactionTest );
	CPPUNIT_TEST( ReleaseTransactionTest );
	CPPUNIT_TEST( RollbackTransactionTest );
	CPPUNIT_TEST( RollbackToPointTest );
	CPPUNIT_TEST( InvalidSavePointConstructionTest );
	CPPUNIT_TEST( SavePointTest );
	CPPUNIT_TEST( InvalidSavePointTest );

	CPPUNIT_TEST_SUITE_END();

	void BeginTransactionTest();
	void BeginImediateTransactionTest();
	void BeginDeferedTransactionTest();
	void BeginExclusiveTransactionTest();
	void CommitTransactionTest();
	void ReleaseTransactionTest();
	void RollbackTransactionTest();
	void RollbackToPointTest();
	void InvalidSavePointConstructionTest();
	void SavePointTest();
	void InvalidSavePointTest();
};

class ColumnDefTest : public CppUnit::TestFixture
{
	CPPUNIT_TEST_SUITE( ColumnDefTest );

	CPPUNIT_TEST( create_a_simple_column );

	CPPUNIT_TEST_SUITE_END();

	void create_a_simple_column();
};

#endif // TEST_SQLITEDEFINITION_H
