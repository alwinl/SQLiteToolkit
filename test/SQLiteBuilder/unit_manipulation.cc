/*
 * unit_manipulation.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

/**
	Classes tested:
		InsertStatement
		UpdateStatement
		DeleteStatement
 **/

 #include "sqlitebuilder.h"

// #include <cstdio>

// using namespace std;

TEST( InsertStatements, without_values_will_insert_defaults )
{
	EXPECT_EQ( InsertStatement( "persons" ).get_sql(), "INSERT INTO persons DEFAULT VALUES;" );
}

TEST( InsertStatements, will_decode_assignments_into_values )
{
	InsertStatement stmt( "persons" );

	stmt.addAssignment( std::make_pair("firstname", "'Joe'") );
	stmt.addAssignment( std::make_pair("lastname", "'Blog'") );

	EXPECT_EQ( stmt.get_sql(), "INSERT INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );" );
}

TEST( InsertStatements, can_assign_named_parameters )
{
	InsertStatement stmt( "persons" );

	stmt.addAssignment( std::make_pair("firstname", ":first") );
	stmt.addAssignment( std::make_pair("lastname", ":second") );

	EXPECT_EQ( stmt.get_sql(), "INSERT INTO persons ( firstname, lastname ) VALUES ( :first, :second );" );
}

TEST( InsertStatements, can_be_build_from_select_statement )
{
	// InsertStatement stmt( "persons" );

	// SelectCore selector( SingleSource( "other" ) );

	// stmt.setSelectStatement( selector );

	// EXPECT_EQ( stmt.get_sql(), "INSERT INTO persons SELECT * FROM other;" );
}

TEST( InsertStatements, can_encode_conflict_resolution_information )
{
	InsertStatement stmt( "persons" );

	stmt.addAssignment( std::make_pair("firstname", Expression("'Joe'")) );
	stmt.addAssignment( std::make_pair("lastname", Expression("'Blog'")) );

	stmt.setConflictResolution( eConflictResolution::CR_REPLACE );

	EXPECT_EQ( stmt.get_sql(), "INSERT OR REPLACE INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );" );
}

TEST( InsertStatements, can_be_constructed_using_builder_pattern )
{
	EXPECT_EQ( InsertStatement( "persons" )
					.addAssignment( std::make_pair("firstname", Expression("'Joe'") ) )
					.addAssignment( std::make_pair("lastname", "'Blog'" ) )
					.setConflictResolution( eConflictResolution::CR_FAIL )
					.get_sql(),
				"INSERT OR FAIL INTO persons ( firstname, lastname ) VALUES ( 'Joe', 'Blog' );" );

	// EXPECT_EQ( InsertStatement( "persons" )
	// 				.setSelectStatement( SelectCore( SingleSource( "other" ) ) )
	// 				.setConflictResolution( eConflictResolution::CR_FAIL )
	// 				.get_sql(),
	// 			"INSERT OR FAIL INTO persons SELECT * FROM other;" );
}


TEST( UpdateStatements, can_be_build_from_string_assignments )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( std::make_pair("firstname", "'Joe'") );
	stmt.addAssignment( std::make_pair("lastname", "'Blog'") );

	EXPECT_EQ( stmt.get_sql(), "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" );
}

TEST( UpdateStatements, cna_be_build_from_expression_assignements )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( std::make_pair("firstname", Expression("'Joe'") ) );
	stmt.addAssignment( std::make_pair("lastname", Expression("'Blog'") ) );

	EXPECT_EQ( stmt.get_sql(), "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" );
}

TEST( UpdateStatements, can_add_an_index_by_clause )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( std::make_pair("firstname", Expression("'Joe'") ) );
	stmt.addAssignment( std::make_pair("lastname", Expression("'Blog'") ) );

	stmt.setIndex( "firstname_idx" );

	EXPECT_EQ( stmt.get_sql(), "UPDATE persons INDEXED BY firstname_idx SET firstname = 'Joe', lastname = 'Blog';" );
}

TEST( UpdateStatements, can_change_an_index_by_clause )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( std::make_pair("firstname", Expression("'Joe'") ) );
	stmt.addAssignment( std::make_pair("lastname", Expression("'Blog'") ) );

	stmt.setIndex( "firstname_idx" );
	stmt.setIndex( "lastname_idx" );

	EXPECT_EQ( stmt.get_sql(), "UPDATE persons INDEXED BY lastname_idx SET firstname = 'Joe', lastname = 'Blog';" );
}

TEST( UpdateStatements, can_have_the_index_by_clause_reset )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( std::make_pair("firstname", Expression("'Joe'") ) );
	stmt.addAssignment( std::make_pair("lastname", Expression("'Blog'") ) );

	stmt.setIndex( "firstname_idx" );

	stmt.setIndex( "" );

	EXPECT_EQ( stmt.get_sql(), "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" );
}

TEST( UpdateStatements, can_add_a_where_clause )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( std::make_pair("firstname", Expression("'Joe'") ) );
	stmt.addAssignment( std::make_pair("lastname", Expression("'Blog'") ) );

	Expression where_clause(Expression("firstname") == Expression("Jane"));

	stmt.setCondition( where_clause );

	EXPECT_EQ( stmt.get_sql(), "UPDATE persons SET firstname = 'Joe', lastname = 'Blog' WHERE (firstname) == (Jane);" );
}

TEST( UpdateStatements, can_have_the_where_clause_reset )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( std::make_pair("firstname", Expression("'Joe'") ) );
	stmt.addAssignment( std::make_pair("lastname", Expression("'Blog'") ) );

	Expression where_clause(Expression("firstname") == Expression("Jane"));

	stmt.setCondition( where_clause );

	stmt.setCondition( EXPR_TRUE );

	EXPECT_EQ( stmt.get_sql(), "UPDATE persons SET firstname = 'Joe', lastname = 'Blog';" );
}

TEST( UpdateStatements, can_add_a_conflict_clause )
{
	UpdateStatement stmt( "persons" );

	stmt.addAssignment( std::make_pair("firstname", Expression("'Joe'") ) );
	stmt.addAssignment( std::make_pair("lastname", Expression("'Blog'") ) );

	stmt.setConflictResolution( eConflictResolution::CR_ROLLBACK );

	EXPECT_EQ( stmt.get_sql(), "UPDATE OR ROLLBACK persons SET firstname = 'Joe', lastname = 'Blog';" );
}

TEST( UpdateStatements, can_be_constructed_using_builder_pattern )
{
	auto stmt = UpdateStatement( "persons" )
			.addAssignment( std::make_pair("firstname", Expression("'Joe'") ) )
			.addAssignment( std::make_pair("lastname", "'Blog'" ) )
			.setConflictResolution( eConflictResolution::CR_IGNORE )
			.setIndex( "index_1" )
			.setCondition( Expression("lastname == 'noone'") );

	EXPECT_EQ( stmt.get_sql(), "UPDATE OR IGNORE persons INDEXED BY index_1 SET firstname = 'Joe', lastname = 'Blog' WHERE lastname == 'noone';" );
}

TEST( ActionStatements, without_a_table_name_will_throw )
{
    EXPECT_THROW( InsertStatement(""), StatementError );
    EXPECT_THROW( UpdateStatement(""), StatementError );
    EXPECT_THROW( DeleteStatement(""), StatementError );
}

TEST( ActionStatements, starting_with_reserved_prefix_will_throw )
{
    EXPECT_THROW( InsertStatement("sqlite_"), StatementError );
    EXPECT_THROW( UpdateStatement("sqlite_"), StatementError );
    EXPECT_THROW( DeleteStatement("sqlite_"), StatementError );
}

TEST( ActionStatements, with_invalid_schema_will_throw )
{
	// We do not support attached databases yet
    EXPECT_THROW( InsertStatement("people", "thedb"), StatementError );
    EXPECT_THROW( UpdateStatement("people", "thedb"), StatementError );
    EXPECT_THROW( DeleteStatement("people", "thedb"), StatementError );
}

TEST( ActionStatements, with_a_table_name_generate_a_statement )
{
	EXPECT_EQ( DeleteStatement("person").get_sql(), "DELETE FROM person;" );
}

TEST( DeleteStatements, can_generate_an_index_by_clause )
{
	DeleteStatement stmt("person");

	stmt.setIndex( "firstname_idx" );

	EXPECT_EQ( stmt.get_sql(), "DELETE FROM person INDEXED BY firstname_idx;" );
}

TEST( DeleteStatements, can_have_the_index_by_clause_changed )
{
	DeleteStatement stmt("person");

	stmt.setIndex( "firstname_idx" );
	stmt.setIndex( "lastname_idx" );

	EXPECT_EQ( stmt.get_sql(), "DELETE FROM person INDEXED BY lastname_idx;" );
}

TEST( DeleteStatements, can_have_the_index_by_clause_removed )
{
	DeleteStatement stmt("person");

	stmt.setIndex( "firstname_idx" );
	stmt.setIndex( "" );

	EXPECT_EQ( stmt.get_sql(), "DELETE FROM person;" );
}

TEST( DeleteStatements, can_have_a_where_clause )
{
	DeleteStatement stmt("person");

	stmt.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );

	EXPECT_EQ( stmt.get_sql(), "DELETE FROM person WHERE (lastname) == (Doe);" );
}

TEST( DeleteStatements, will_discard_redundant_expressions )
{
	DeleteStatement stmt("person");

	stmt.setCondition( Expression(Expression( "lastname" ) == Expression( "Doe" )) || Expression( EXPR_TRUE ) );

	EXPECT_EQ( stmt.get_sql(), "DELETE FROM person;" );
}

TEST( DeleteStatements, can_be_constructed_piece_by_piece )
{
	DeleteStatement stmt("person", "temp");

	stmt.setIndex( "firstname_idx" );
	stmt.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );

	EXPECT_EQ( stmt.get_sql(), "DELETE FROM temp.person INDEXED BY firstname_idx WHERE (lastname) == (Doe);" );
}

TEST( DeleteStatements, can_be_constructed_using_builder_pattern )
{
	DeleteStatement stmt = DeleteStatement("person")
			.setIndex( "firstname_idx" )
			.setCondition( Expression( "lastname" ) == Expression( "Doe" ) );

	EXPECT_EQ( stmt.get_sql(), "DELETE FROM person INDEXED BY firstname_idx WHERE (lastname) == (Doe);" );
}
