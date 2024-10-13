#
# CMakeLists.txt Copyright 2024 Alwin Leerling dna.leerling@gmail.com
#
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 2 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; if not, write to the Free Software
# Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston,
# MA 02110-1301, USA.
#

find_package(PkgConfig REQUIRED)
pkg_check_modules( CPPUNIT REQUIRED cppunit)

add_library( StatementBuilderTest_setup INTERFACE )
target_compile_definitions( StatementBuilderTest_setup INTERFACE ${CPPUNIT_CFLAGS_OTHER} )
target_include_directories( StatementBuilderTest_setup INTERFACE ${CPPUNIT_INCLUDE_DIRS} )
target_link_directories( StatementBuilderTest_setup INTERFACE ${CPPUNIT_LIBRARY_DIRS} )
target_link_libraries( StatementBuilderTest_setup INTERFACE ${CPPUNIT_LIBRARIES} )

add_executable(

	StatementBuilderTest

	test_runner.cc
	test_sqliteexpression.h
	test_sqlitemanipulation.h
	test_sqlitedefinition.h
	test_sqlitedefinition.cc
	test_sqliteexpression.cc
	test_sqlitemanipulation.cc
)

target_link_libraries(StatementBuilderTest PRIVATE StatementBuilderTest_setup SQLStatementBuilder)

add_test( SQLiteDropStatementTest::NoTableNameTest StatementBuilderTest SQLiteDropStatementTest::NoTableNameTest )
add_test( SQLiteDropStatementTest::SimpleTableTest StatementBuilderTest SQLiteDropStatementTest::SimpleTableTest )
add_test( SQLiteDropStatementTest::SimpleIndexTest StatementBuilderTest SQLiteDropStatementTest::SimpleIndexTest )
add_test( SQLiteDropStatementTest::SimpleTriggerTest StatementBuilderTest SQLiteDropStatementTest::SimpleTriggerTest )
add_test( SQLiteDropStatementTest::SimpleViewTest StatementBuilderTest SQLiteDropStatementTest::SimpleViewTest )
add_test( SQLiteDropStatementTest::DatabaseNameTest StatementBuilderTest SQLiteDropStatementTest::DatabaseNameTest )
add_test( SQLiteDropStatementTest::IfExistTest StatementBuilderTest SQLiteDropStatementTest::IfExistTest )
add_test( SQLiteDropStatementTest::IfNotExistTest StatementBuilderTest SQLiteDropStatementTest::IfNotExistTest )
add_test( SQLiteTransactionStatementTest::BeginTransactionTest StatementBuilderTest SQLiteTransactionStatementTest::BeginTransactionTest )
add_test( SQLiteTransactionStatementTest::BeginImediateTransactionTest StatementBuilderTest SQLiteTransactionStatementTest::BeginImediateTransactionTest )
add_test( SQLiteTransactionStatementTest::BeginDeferedTransactionTest StatementBuilderTest SQLiteTransactionStatementTest::BeginDeferedTransactionTest )
add_test( SQLiteTransactionStatementTest::BeginExclusiveTransactionTest StatementBuilderTest SQLiteTransactionStatementTest::BeginExclusiveTransactionTest )
add_test( SQLiteTransactionStatementTest::CommitTransactionTest StatementBuilderTest SQLiteTransactionStatementTest::CommitTransactionTest )
add_test( SQLiteTransactionStatementTest::ReleaseTransactionTest StatementBuilderTest SQLiteTransactionStatementTest::ReleaseTransactionTest )
add_test( SQLiteTransactionStatementTest::RollbackTransactionTest StatementBuilderTest SQLiteTransactionStatementTest::RollbackTransactionTest )
add_test( SQLiteTransactionStatementTest::RollbackToPointTest StatementBuilderTest SQLiteTransactionStatementTest::RollbackToPointTest )
add_test( SQLiteTransactionStatementTest::InvalidSavePointConstructionTest StatementBuilderTest SQLiteTransactionStatementTest::InvalidSavePointConstructionTest )
add_test( SQLiteTransactionStatementTest::SavePointTest StatementBuilderTest SQLiteTransactionStatementTest::SavePointTest )
add_test( SQLiteTransactionStatementTest::InvalidSavePointTest StatementBuilderTest SQLiteTransactionStatementTest::InvalidSavePointTest )
add_test( ColumnDefTest::create_a_simple_column StatementBuilderTest ColumnDefTest::create_a_simple_column )
add_test( SQLiteExpressionConstructorTests::DefaultConstruction StatementBuilderTest SQLiteExpressionConstructorTests::DefaultConstruction )
add_test( SQLiteExpressionConstructorTests::CopyConstruction StatementBuilderTest SQLiteExpressionConstructorTests::CopyConstruction )
add_test( SQLiteExpressionConstructorTests::DoubleConstruction StatementBuilderTest SQLiteExpressionConstructorTests::DoubleConstruction )
add_test( SQLiteExpressionConstructorTests::IntegerConstruction StatementBuilderTest SQLiteExpressionConstructorTests::IntegerConstruction )
add_test( SQLiteExpressionConstructorTests::StringConstruction StatementBuilderTest SQLiteExpressionConstructorTests::StringConstruction )
add_test( SQLiteExpressionConstructorTests::ULongConstruction StatementBuilderTest SQLiteExpressionConstructorTests::ULongConstruction )
add_test( SQLiteExpressionConstructorTests::UShortConstruction StatementBuilderTest SQLiteExpressionConstructorTests::UShortConstruction )
add_test( SQLiteExpressionTest::PredefinedObjectsTests StatementBuilderTest SQLiteExpressionTest::PredefinedObjectsTests )
add_test( SQLiteExpressionTest::LogicalOperatorTests StatementBuilderTest SQLiteExpressionTest::LogicalOperatorTests )
add_test( SQLiteExpressionTest::NumericOperatorTests StatementBuilderTest SQLiteExpressionTest::NumericOperatorTests )
add_test( SQLiteExpressionTest::CombinatorialTest StatementBuilderTest SQLiteExpressionTest::CombinatorialTest )
add_test( SQLiteCreateTest::NoTableNameTest StatementBuilderTest SQLiteCreateTest::NoTableNameTest )
add_test( SQLiteCreateTest::SimpleTableName StatementBuilderTest SQLiteCreateTest::SimpleTableName )
add_test( SQLiteCreateTest::TableAndDBName StatementBuilderTest SQLiteCreateTest::TableAndDBName )
add_test( SQLiteCreateTest::SimpleAssignments StatementBuilderTest SQLiteCreateTest::SimpleAssignments )
add_test( SQLiteCreateTest::SelectAssignment StatementBuilderTest SQLiteCreateTest::SelectAssignment )
add_test( SQLiteCreateTest::ConflictTest StatementBuilderTest SQLiteCreateTest::ConflictTest )
add_test( SQLiteCreateTest::TemporyTest1 StatementBuilderTest SQLiteCreateTest::TemporyTest1 )
add_test( SQLiteCreateTest::TemporyTest2 StatementBuilderTest SQLiteCreateTest::TemporyTest2 )
add_test( SQLiteSingleSourceTest::NoTableNameTest StatementBuilderTest SQLiteSingleSourceTest::NoTableNameTest )
add_test( SQLiteSingleSourceTest::SimpleTableNameTest StatementBuilderTest SQLiteSingleSourceTest::SimpleTableNameTest )
add_test( SQLiteSingleSourceTest::TableNameWithDBTest StatementBuilderTest SQLiteSingleSourceTest::TableNameWithDBTest )
add_test( SQLiteSingleSourceTest::SelectStmtTest StatementBuilderTest SQLiteSingleSourceTest::SelectStmtTest )
add_test( SQLiteSingleSourceTest::AliasTest StatementBuilderTest SQLiteSingleSourceTest::AliasTest )
add_test( SQLiteSingleSourceTest::IndexTest StatementBuilderTest SQLiteSingleSourceTest::IndexTest )
add_test( SQLiteSingleSourceTest::ClearAliasTest StatementBuilderTest SQLiteSingleSourceTest::ClearAliasTest )
add_test( SQLiteSingleSourceTest::ClearIndexTest StatementBuilderTest SQLiteSingleSourceTest::ClearIndexTest )
add_test( SQLiteSingleSourceTest::Tempory1 StatementBuilderTest SQLiteSingleSourceTest::Tempory1 )
add_test( SQLiteSingleSourceTest::Tempory2 StatementBuilderTest SQLiteSingleSourceTest::Tempory2 )
add_test( SQLiteSingleJoinSourceTest::ConstructionTest StatementBuilderTest SQLiteSingleJoinSourceTest::ConstructionTest )
add_test( SQLiteSingleJoinSourceTest::InnerJoinTest StatementBuilderTest SQLiteSingleJoinSourceTest::InnerJoinTest )
add_test( SQLiteSingleJoinSourceTest::LeftJoinTest StatementBuilderTest SQLiteSingleJoinSourceTest::LeftJoinTest )
add_test( SQLiteSingleJoinSourceTest::OuterJoinTest StatementBuilderTest SQLiteSingleJoinSourceTest::OuterJoinTest )
add_test( SQLiteSingleJoinSourceTest::LeftOuterJoinTest StatementBuilderTest SQLiteSingleJoinSourceTest::LeftOuterJoinTest )
add_test( SQLiteSingleJoinSourceTest::ExpressionConstraint StatementBuilderTest SQLiteSingleJoinSourceTest::ExpressionConstraint )
add_test( SQLiteSingleJoinSourceTest::ColumnConstraint StatementBuilderTest SQLiteSingleJoinSourceTest::ColumnConstraint )
add_test( SQLiteSelectCoreTest::SimpleConstructionTest StatementBuilderTest SQLiteSelectCoreTest::SimpleConstructionTest )
add_test( SQLiteSelectCoreTest::InvalidConstructionTest StatementBuilderTest SQLiteSelectCoreTest::InvalidConstructionTest )
add_test( SQLiteSelectCoreTest::AddResultColumn StatementBuilderTest SQLiteSelectCoreTest::AddResultColumn )
add_test( SQLiteSelectCoreTest::AddResultColumns StatementBuilderTest SQLiteSelectCoreTest::AddResultColumns )
add_test( SQLiteSelectCoreTest::AddJoinSource StatementBuilderTest SQLiteSelectCoreTest::AddJoinSource )
add_test( SQLiteSelectCoreTest::AddJoinSources StatementBuilderTest SQLiteSelectCoreTest::AddJoinSources )
add_test( SQLiteSelectCoreTest::AddOrderingTerm StatementBuilderTest SQLiteSelectCoreTest::AddOrderingTerm )
add_test( SQLiteSelectCoreTest::AddOrderingTerms StatementBuilderTest SQLiteSelectCoreTest::AddOrderingTerms )
add_test( SQLiteSelectCoreTest::AddWhereClause StatementBuilderTest SQLiteSelectCoreTest::AddWhereClause )
add_test( SQLiteSelectCoreTest::AddHavingWithOrderingTermClause StatementBuilderTest SQLiteSelectCoreTest::AddHavingWithOrderingTermClause )
add_test( SQLiteSelectCoreTest::AddHavingWithoutOrderingTermClause StatementBuilderTest SQLiteSelectCoreTest::AddHavingWithoutOrderingTermClause )
add_test( SQLiteRetrieveTest::NoTableNameTest StatementBuilderTest SQLiteRetrieveTest::NoTableNameTest )
add_test( SQLiteRetrieveTest::SimpleConstructionTest StatementBuilderTest SQLiteRetrieveTest::SimpleConstructionTest )
add_test( SQLiteRetrieveTest::ExtraSelectCoreTest StatementBuilderTest SQLiteRetrieveTest::ExtraSelectCoreTest )
add_test( SQLiteRetrieveTest::MultipleSelectCoresTest StatementBuilderTest SQLiteRetrieveTest::MultipleSelectCoresTest )
add_test( SQLiteRetrieveTest::SingleOrderingTermTest StatementBuilderTest SQLiteRetrieveTest::SingleOrderingTermTest )
add_test( SQLiteRetrieveTest::MultipleOrderingTermTest StatementBuilderTest SQLiteRetrieveTest::MultipleOrderingTermTest )
add_test( SQLiteRetrieveTest::AddLimitTest StatementBuilderTest SQLiteRetrieveTest::AddLimitTest )
add_test( SQLiteRetrieveTest::AddLimitAndOffsetTest StatementBuilderTest SQLiteRetrieveTest::AddLimitAndOffsetTest )
add_test( SQLiteRetrieveTest::TemporyTest StatementBuilderTest SQLiteRetrieveTest::TemporyTest )
add_test( SQLiteSimpleSelectTest::NoTableNameTest StatementBuilderTest SQLiteSimpleSelectTest::NoTableNameTest )
add_test( SQLiteSimpleSelectTest::SimpleConstructionTest StatementBuilderTest SQLiteSimpleSelectTest::SimpleConstructionTest )
add_test( SQLiteSimpleSelectTest::TableAliasTest StatementBuilderTest SQLiteSimpleSelectTest::TableAliasTest )
add_test( SQLiteSimpleSelectTest::OneColumnTest StatementBuilderTest SQLiteSimpleSelectTest::OneColumnTest )
add_test( SQLiteSimpleSelectTest::MultipleColumnTest StatementBuilderTest SQLiteSimpleSelectTest::MultipleColumnTest )
add_test( SQLiteSimpleSelectTest::FilterTest StatementBuilderTest SQLiteSimpleSelectTest::FilterTest )
add_test( SQLiteSimpleSelectTest::GroupByTest StatementBuilderTest SQLiteSimpleSelectTest::GroupByTest )
add_test( SQLiteSimpleSelectTest::SingleOrderingTermTest StatementBuilderTest SQLiteSimpleSelectTest::SingleOrderingTermTest )
add_test( SQLiteSimpleSelectTest::MultipleOrderingTermTest StatementBuilderTest SQLiteSimpleSelectTest::MultipleOrderingTermTest )
add_test( SQLiteSimpleSelectTest::AddLimitTest StatementBuilderTest SQLiteSimpleSelectTest::AddLimitTest )
add_test( SQLiteSimpleSelectTest::AddLimitAndOffsetTest StatementBuilderTest SQLiteSimpleSelectTest::AddLimitAndOffsetTest )
add_test( SQLiteSimpleSelectTest::TemporyTest StatementBuilderTest SQLiteSimpleSelectTest::TemporyTest )
add_test( SQLiteUpdateTest::NoTableNameTest StatementBuilderTest SQLiteUpdateTest::NoTableNameTest )
add_test( SQLiteUpdateTest::NoAssignmentsTest StatementBuilderTest SQLiteUpdateTest::NoAssignmentsTest )
add_test( SQLiteUpdateTest::TableNameAndSimpleAssignmentsTest StatementBuilderTest SQLiteUpdateTest::TableNameAndSimpleAssignmentsTest )
add_test( SQLiteUpdateTest::TableNameAndStringAssignmentsTest StatementBuilderTest SQLiteUpdateTest::TableNameAndStringAssignmentsTest )
add_test( SQLiteUpdateTest::TableNameWithDBNameTest StatementBuilderTest SQLiteUpdateTest::TableNameWithDBNameTest )
add_test( SQLiteUpdateTest::IndexTest StatementBuilderTest SQLiteUpdateTest::IndexTest )
add_test( SQLiteUpdateTest::ChangeIndexTest StatementBuilderTest SQLiteUpdateTest::ChangeIndexTest )
add_test( SQLiteUpdateTest::ResetIndexTest StatementBuilderTest SQLiteUpdateTest::ResetIndexTest )
add_test( SQLiteUpdateTest::ConditionTest StatementBuilderTest SQLiteUpdateTest::ConditionTest )
add_test( SQLiteUpdateTest::ResetConditionTest StatementBuilderTest SQLiteUpdateTest::ResetConditionTest )
add_test( SQLiteUpdateTest::ConflictTest StatementBuilderTest SQLiteUpdateTest::ConflictTest )
add_test( SQLiteUpdateTest::TemporyTest StatementBuilderTest SQLiteUpdateTest::TemporyTest )
add_test( SQLiteDeleteTest::NoTableNameTest StatementBuilderTest SQLiteDeleteTest::NoTableNameTest )
add_test( SQLiteDeleteTest::SimpleTest StatementBuilderTest SQLiteDeleteTest::SimpleTest )
add_test( SQLiteDeleteTest::SimpleWithDBNameTest StatementBuilderTest SQLiteDeleteTest::SimpleWithDBNameTest )
add_test( SQLiteDeleteTest::IndexTest StatementBuilderTest SQLiteDeleteTest::IndexTest )
add_test( SQLiteDeleteTest::ChangeIndexTest StatementBuilderTest SQLiteDeleteTest::ChangeIndexTest )
add_test( SQLiteDeleteTest::ResetIndexTest StatementBuilderTest SQLiteDeleteTest::ResetIndexTest )
add_test( SQLiteDeleteTest::ConditionTest StatementBuilderTest SQLiteDeleteTest::ConditionTest )
add_test( SQLiteDeleteTest::ResetConditionTest StatementBuilderTest SQLiteDeleteTest::ResetConditionTest )
add_test( SQLiteDeleteTest::EverythingTest StatementBuilderTest SQLiteDeleteTest::EverythingTest )
add_test( SQLiteDeleteTest::TemporyTest StatementBuilderTest SQLiteDeleteTest::TemporyTest )
