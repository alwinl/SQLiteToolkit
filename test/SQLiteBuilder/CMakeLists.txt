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

find_package(GTest CONFIG REQUIRED)

add_executable(
	DataManipulationTests

	unit_manipulation.cc
	# unit_query.cc
)

add_executable(
	DataDefinitionTests

	unit_creators.cc
	unit_definition.cc
)

add_executable(
	ExpressionTests

	unit_expression.cc
)

add_executable(
	IntegrationTests

	int_createtable.cc
)

target_link_libraries( DataManipulationTests PRIVATE SQLiteBuilder GTest::gtest_main )
target_link_libraries( DataDefinitionTests PRIVATE SQLiteBuilder GTest::gtest_main )
target_link_libraries( ExpressionTests PRIVATE SQLiteBuilder GTest::gtest_main )
target_link_libraries( IntegrationTests PRIVATE SQLiteBuilder SQLiteAccess GTest::gtest_main )

include( GoogleTest )
gtest_discover_tests( DataManipulationTests DataDefinitionTests ExpressionTests IntegrationTests )
