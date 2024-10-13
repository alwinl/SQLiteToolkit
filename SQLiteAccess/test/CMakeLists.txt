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

add_library( DBAccessTest_setup INTERFACE )
target_compile_definitions( DBAccessTest_setup INTERFACE ${CPPUNIT_CFLAGS_OTHER} )
target_include_directories( DBAccessTest_setup INTERFACE ${CPPUNIT_INCLUDE_DIRS} )
target_link_directories( DBAccessTest_setup INTERFACE ${CPPUNIT_LIBRARY_DIRS} )
target_link_libraries( DBAccessTest_setup INTERFACE ${CPPUNIT_LIBRARIES} )

add_executable(

	DBAccessTest

	test_runner.cc

	test_sqlitestatement.h
	test_sqliteconnection.h
	test_connectionmove.h
	test_compilation.h
	test_compilation.cc
	test_sqliteaccesserror.h
	test_sqliteconnection.cc
	test_sqilteaccesserror.cc
	test_sqlitestatement.cc
	test_connectionmove.cc
)

target_link_libraries(DBAccessTest PRIVATE DBAccess DBAccessTest_setup)

add_test(CompilationTest::valid_statement_should_compile DBAccessTest CompilationTest::valid_statement_should_compile)
add_test(CompilationTest::invalid_statement_should_fail DBAccessTest CompilationTest::invalid_statement_should_fail)
add_test(CompilationTest::empty_statement_should_fail DBAccessTest CompilationTest::empty_statement_should_fail)
add_test(CompilationTest::comment_only_statement_should_fail DBAccessTest CompilationTest::comment_only_statement_should_fail)

add_test(ConnectionMoveTest::test_copy_constructor DBAccessTest ConnectionMoveTest::test_copy_constructor)
add_test(ConnectionMoveTest::copies_should_point_to_the_same_pimpl_target DBAccessTest ConnectionMoveTest::copies_should_point_to_the_same_pimpl_target)
add_test(ConnectionMoveTest::reassigning_to_different_connection_should_update_pimpl DBAccessTest ConnectionMoveTest::reassigning_to_different_connection_should_update_pimpl)
add_test(ConnectionMoveTest::multiple_prepared_statements DBAccessTest ConnectionMoveTest::multiple_prepared_statements)

add_test( SQLiteAccesErrorTest::CheckThrow DBAccessTest SQLiteAccesErrorTest::CheckThrow)
add_test( SQLiteAccesErrorTest::CheckEmptyString DBAccessTest SQLiteAccesErrorTest::CheckEmptyString)
add_test( SQLiteAccesErrorTest::CheckNegativeCode DBAccessTest SQLiteAccesErrorTest::CheckNegativeCode)
add_test( SQLiteAccesErrorTest::CheckPositiveCode DBAccessTest SQLiteAccesErrorTest::CheckPositiveCode)

add_test( SQLiteConnectionTest::ConstructValidNameTest DBAccessTest SQLiteConnectionTest::ConstructValidNameTest)
add_test( SQLiteConnectionTest::ConstructEmptyNameTest DBAccessTest SQLiteConnectionTest::ConstructEmptyNameTest)
add_test( SQLiteConnectionTest::ConstructInvalidNameTest DBAccessTest SQLiteConnectionTest::ConstructInvalidNameTest)

add_test( SQLiteStatementTest::ParameterTest DBAccessTest SQLiteStatementTest::ParameterTest)
