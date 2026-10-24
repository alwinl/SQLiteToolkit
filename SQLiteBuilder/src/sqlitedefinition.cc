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
 *
 *
 */

/**
 *  @file sqlitedefinition.cpp implementation of the DDF classes
 *
 *
 *	Implements:
 *		ForeignKeyClause
 *		ColumnDef
 *
 *		CreateTableStatement
 *		CreateIndexStatement
 *		CreateViewStatement
 *		CreateTriggerStatement
 *
 *		DropStatement
 ******************************************************************/

#include "sqlitebuilder.h"	 // own header

#include <numeric>

/**

	data-definition-statement ::= create-table-statement | create-index-statement | create-view-statement |
									create-trigger-statement | drop-statement

 	create-table-statement ::= CREATE [TEMP | TEMPORARY] TABLE [IF NOT EXISTS] [database-name .] table-name
									( column-def [, column-def]* [, table-constraint]* ) [ WITHOUT ROWID ] |
									AS select-statement

	create-index-statement ::= CREATE [UNIQUE] INDEX [IF NOT EXIST] [database-name .] index-name ON table-name
									( indexed-column [, indexed-column]* )

	create-view-statement ::= CREATE [TEMP | TEMPORARY] VIEW [IF NOT EXISTS] [database-name .] view-name AS select-statement

	create-trigger-statement ::= CREATE [TEMP | TEMPORARY] TRIGGER [IF NOT EXISTS] [database-name .] trigger-name [ BEFORE | AFTER | INSTEAD OF ]
					{ DELETE | INSERT | UPDATE OF column-name [, column-name]* } ON table-name [FOR EACH ROW] [WHEN expr]
					BEGIN
						insert-statement | delete-statement | select-statement | update-statement ;
						[insert-statement | delete-statement | select-statement | update-statement ;]*
					END

	drop-statement ::= DROP ( TABLE | INDEX | TRIGGER | VIEW ) [IF EXISTS] [database-name .] object-name

	column-def := column-name [type-name [ (number) | (number , number) ] ] [column-constraint]*

	table-constraint ::= [ CONSTRAINT name ]
						   {
								PRIMARY KEY ( indexed-column [, indexed-column]* ) [ conflict-clause ] |
								UNIQUE ( indexed-column [, indexed-column]* ) [ conflict-clause ]      |
								CHECK ( expr )                                                     |
								FOREIGN KEY ( column-name [, column-name]* ) foreign-key-clause
						   }

	indexed-column ::= column-name [ COLLATE collation-name ] [ASC | DESC]


	column-constraint ::= [CONSTRAINT name]
						   {
								PRIMARY KEY [ASC | DESC ] conflict-clause [AUTOINCREMENT] |
								NOT NULL conflict-clause                                  |
								UNIQUE conflict-clause                                    |
								CHECK ( expr )                                            |
								DEFAULT { signed-number | literal-value | ( expr )        |
								foreign-key-clause
						   }

	conflict-clause ::= ON CONFLICT { ROLLBACK, ABORT, FAIL, IGNORE, REPLACE }

	foreign-key-clause ::= REFERENCES foreign-table-name [ ( column-name [, column-name]* )
							[ {
								ON { DELETE | UPDATE } { SET { NULL | DEFAULT } | CASCADE | RESTRICT | NO ACTION } |
								[NOT] DEFERRABLE [ INITIALLY { DEFERRED | IMMEDIATE }
							} ]
*/

IndexedColumn::IndexedColumn( Expression expression ) : m_expression( expression )
{
	if( expression.to_sql().empty() )
			throw StatementError( "Cannot create a named indexed column without a name" );
}

std::string IndexedColumn::get_sql() const
{
	std::string ret = m_expression.to_sql();

	if( ! m_collation.empty() ) ret += " collate " + m_collation;
	if( m_descending ) ret += " desc";

	return ret;
}

ColumnConstraint ColumnConstraint::make_primary( ConflictClause::ResolutionType conflict_clause, std::string name )
{
	ColumnConstraint constraint( ConstraintTypes::PRIMARY, name );
	constraint.conflict_clause = conflict_clause;
	return constraint;
}

ColumnConstraint ColumnConstraint::make_notnull( ConflictClause::ResolutionType conflict_clause, std::string name )
{
	ColumnConstraint constraint( ConstraintTypes::NOTNULL, name );
	return constraint;
}


ColumnConstraint ColumnConstraint::make_unique( ConflictClause::ResolutionType conflict_clause, std::string name )
{
	ColumnConstraint constraint( ConstraintTypes::UNIQUE, name );
	constraint.conflict_clause = conflict_clause;
	return constraint;
}


ColumnConstraint ColumnConstraint::make_check( Expression expression, std::string name )
{
	ColumnConstraint constraint( ConstraintTypes::CHECK, name );
	constraint.expression = expression;
	return constraint;
}

ColumnConstraint ColumnConstraint::make_default( Expression expression, std::string name )
{
	ColumnConstraint constraint( ConstraintTypes::DEFAULT, name );
	constraint.expression = expression;
	return constraint;
}

ColumnConstraint ColumnConstraint::make_collate( std::string collate_name, std::string name )
{
	ColumnConstraint constraint( ConstraintTypes::COLLATE, name );
	constraint.collate_name = collate_name;
	return constraint;
}

ColumnConstraint ColumnConstraint::make_foreign_key( std::string name )
{
	ColumnConstraint constraint( ConstraintTypes::FOREIGN, name );
	return constraint;
}

ColumnConstraint ColumnConstraint::make_generated( Expression expression, std::string name )
{
	ColumnConstraint constraint( ConstraintTypes::GENERATED, name );
	constraint.expression = expression;
	return constraint;
}

std::string ColumnConstraint::get_sql() const
{
	std::string ret;

	if( ! name.empty() )
		ret += "constraint " + name;

	switch( type ) {
	case ConstraintTypes::PRIMARY:
		ret += "primary key";
		if( is_descending ) ret += " desc";
		ret += conflict_clause.get_sql();
		if( is_autoinc ) ret += " autoincrement";
		break;

	case ConstraintTypes::NOTNULL:
		ret += " not null " + conflict_clause.get_sql();
		break;

	case ConstraintTypes::UNIQUE:
		ret += " unique " + conflict_clause.get_sql();
		break;

	case ConstraintTypes::CHECK:
		ret += " check( " + expression.to_sql() + " )";
		break;

	case ConstraintTypes::DEFAULT:
		ret += " default( " + expression.to_sql() + " )";
		break;

	case ConstraintTypes::COLLATE:
		ret += " collate " + collate_name;
		break;

	case ConstraintTypes::FOREIGN:
		// ret += " primary key ";
		break;

	case ConstraintTypes::GENERATED:
		ret += " as ( " +  expression.to_sql() + " )";
		if( is_stored )
			ret += "stored";
		break;
	};

	return ret;
}

std::string ColumnDef::get_sql() const
{
	if( m_name.empty() )
		throw StatementError( "error invalid column" );

	std::string sql = m_name + " " + m_type.get_sql();

	if( ! m_constraints.empty() )
		sql += std::accumulate( std::next( m_constraints.begin() ), m_constraints.end(), m_constraints[0].get_sql(),
				[]( std::string init, const ColumnConstraint& constraint )
					{ return std::move( init ) + constraint.get_sql(); }
		);

	return sql;
}

// Factory constructors
TableConstraint TableConstraint::make_primary( IndexedColumn column, ConflictClause::ResolutionType conflict_clause, std::string name )
{
	TableConstraint constraint( name, Type::PRIMARY, conflict_clause );
	constraint.m_indexed_columns.push_back( column );
	return constraint;
}

TableConstraint TableConstraint::make_unique( IndexedColumn column, ConflictClause::ResolutionType conflict_clause, std::string name )
{
	TableConstraint constraint( name, Type::UNIQUE, conflict_clause );
	constraint.m_indexed_columns.push_back( column );
	return constraint;
}

TableConstraint TableConstraint::make_check( Expression expression, std::string name )
{
	TableConstraint constraint( name, Type::CHECK, ConflictClause::ResolutionType::NONE );
	constraint.expression = expression;
	return constraint;
}

TableConstraint TableConstraint::make_foreign_key( std::string column, std::string name )
{
	TableConstraint constraint( name, Type::FOREIGN, ConflictClause::ResolutionType::NONE );
	constraint.column_names.push_back( column );
	return constraint;
}

std::string TableConstraint::get_sql() const
{
	std::string ret;

	if( !name.empty() )
		ret = "constraint " + name;

	if( type == Type::PRIMARY ) {

		ret += "primary key( ";

		if( is_auto_increment ) {
			ret += m_indexed_columns[0].get_sql() + " autoincrement";
		} else {
			ret += std::accumulate( std::next( m_indexed_columns.begin() ), m_indexed_columns.end(), m_indexed_columns[0].get_sql(),
							[](std::string collector, const IndexedColumn& item ){ return std::move(collector) + ", " + item.get_sql(); }
					);
		}

		ret += " )" + conflict_clause.get_sql();

	} else if( type == Type::UNIQUE ) {

		ret += "unique( "
			+ 	 std::accumulate( std::next( m_indexed_columns.begin() ), m_indexed_columns.end(), m_indexed_columns[0].get_sql(),
						[](std::string collector, const IndexedColumn& item ){ return std::move(collector) + ", " + item.get_sql(); }
				)
			+ " )" + conflict_clause.get_sql();

	} else if( type == Type::CHECK ) {

		ret += "check( "
			+ expression.to_sql()
			+ " )";

	} else if( type == Type::FOREIGN) {

		ret += "foreign key( "
			+ 	 std::accumulate( std::next( column_names.begin() ), column_names.end(), column_names[0],
						[](std::string collector, const std::string& item ){ return std::move(collector) + ", " + item; }
					)
			+ " )";
	}

	return ret;
}

/** Create tables in a database

	create-table-statement   ::= CREATE [TEMP | TEMPORARY] TABLE [IF NOT EXISTS] [schema-name .] table-name
									( column-def [, column-def]* [, table-constraint]* ) |
									AS select-statement
*/
CreateTableStatement::CreateTableStatement( std::string table_name, std::string schema_name )
	: SQLiteStatement( ), m_table_name(table_name), m_schema_name(schema_name)
{
	if( m_table_name.empty() )
        throw StatementError( "create table statement invalid without table name" );

	if( m_table_name.substr(0, 7) == "sqlite_" )
        throw StatementError( "table name is not allowed to start with \"sqlite_\"" );

	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
	// or "main". No schema name means main database.
	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
		throw StatementError( "Attached databases are currently not supported" );
}

std::string CreateTableStatement::to_sql() const
{
	if( m_columns.empty() && !m_select_stmt.has_value() )
        throw StatementError( "create table statement invalid without columns or a select statement" );

	std::string ret( "create table " );

	if( ! m_is_overwrite )
		ret += "if not exists ";

	if( m_is_temp_db )
		ret += "temp.";
	else if( !m_schema_name.empty() )
		ret += m_schema_name + ".";

	ret += m_table_name;

	if( m_select_stmt.has_value() )
		ret += " as " + m_select_stmt->get_sql();	// the get_sql call already adds a ';'
	else {
		ret += "( ";

		ret += std::accumulate( std::next( m_columns.begin() ), m_columns.end(), m_columns[0].get_sql(),
			[](std::string collector, const ColumnDef& item )
				{ return std::move(collector) + ", " + item.get_sql(); }
		);

		if( ! m_constraints.empty() )
			ret += std::accumulate( m_constraints.begin(), m_constraints.end(), std::string(),
				[]( std::string collector, const TableConstraint& constraint )
					{ return std::move( collector) + ", " + constraint.get_sql(); }
		 );


		ret += " );";
	}

	return ret;
}

/** Create indices in a database

	create-index-statement   ::= CREATE [UNIQUE] INDEX [IF NOT EXIST] [database-name .] index-name ON table-name
									( indexed-column [, indexed-column]* )
*/
CreateIndexStatement::CreateIndexStatement(std::string index_name, std::string table_name, std::string schema_name)
	: SQLiteStatement( ), m_index_name(index_name), m_schema_name(schema_name), m_table_name(table_name)
{
	if( m_index_name.empty() || m_table_name.empty() )
        throw StatementError( "create index statement invalid without an index and a table name" );

	if( m_index_name.substr(0, 7) == "sqlite_" )
        throw StatementError( "index name is not allowed to start with \"sqlite_\"" );

	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
	// or "main". No schema name means main database.
	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
		throw StatementError( "Attached databases are currently not supported" );
}

std::string CreateIndexStatement::to_sql() const
{
	if( m_indexed_columns.empty() )
        throw StatementError( "create index statement invalid without a column" );

	std::string ret( "create " );

	if( m_unique )
		ret += "unique ";

	ret += "index";

	if( ! m_is_overwrite )
		ret += "if not exists ";

	if( m_is_temp_db )
		ret += "temp.";
	else if( !m_schema_name.empty() )
		ret += m_schema_name + ".";

	ret += m_index_name + " on " + m_table_name + "( ";

	auto column_collector = [](std::string collector, const IndexedColumn& item ) { return std::move(collector) + ", " + item.get_sql(); };

	ret += std::accumulate( std::next( m_indexed_columns.begin() ), m_indexed_columns.end(), m_indexed_columns[0].get_sql(), column_collector );

	ret += " );";

	if( ! m_where.is_equal( EXPR_TRUE ) )
		ret += m_where.to_sql();

	return ret + ';';
}


/** Create views in a database

	create-view-statement    ::= CREATE [TEMP | TEMPORARY] VIEW [IF NOT EXISTS] [database-name .] view-name AS select-statement
*/
CreateViewStatement::CreateViewStatement( std::string view_name, const SelectStatement& select, std::string schema_name )
	: SQLiteStatement( ), m_view_name(view_name), m_schema_name(schema_name), m_select_stmt(select)
{
	if( m_view_name.empty() )
        throw StatementError( "create view statement invalid without a name" );

	if( m_view_name.substr(0, 7) == "sqlite_" )
        throw StatementError( "view name is not allowed to start with \"sqlite_\"" );

	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
	// or "main". No schema name means main database.
	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
		throw StatementError( "Attached databases are currently not supported" );
}

std::string CreateViewStatement::to_sql() const
{
	std::string ret( "create view " );

	if( ! m_is_overwrite )
		ret += "if not exists ";

	if( m_is_temp_db )
		ret += "temp.";
	else if( !m_schema_name.empty() )
		ret += m_schema_name + ".";

	return 	ret + m_view_name + " as " + m_select_stmt.get_sql() + ';';
}

/** Create triggers in a database

	create-trigger-statement ::= CREATE [TEMP | TEMPORARY] TRIGGER [IF NOT EXISTS] [database-name .] trigger-name [ BEFORE | AFTER | INSTEAD OF ]
					{ DELETE | INSERT | UPDATE OF column-name [, column-name]* } ON table-name [FOR EACH ROW] [WHEN expr]
					BEGIN
						insert-statement | delete-statement | select-statement | update-statement ;
						[insert-statement | delete-statement | select-statement | update-statement ;]*
					END
*/
CreateTriggerStatement::CreateTriggerStatement( std::string trigger_name, eTriggerSignals signal, std::string table_name, std::string schema_name )
	: SQLiteStatement( ), m_trigger_name(trigger_name), m_schema_name(schema_name), m_signal( signal), m_table_name( table_name )
{
	if( m_trigger_name.empty() || m_table_name.empty() )
        throw StatementError( "create trigger statement invalid without a trigger or table name" );

	if( m_trigger_name.substr(0, 7) == "sqlite_" )
        throw StatementError( "trigger name is not allowed to start with \"sqlite_\"" );

	// We are not suppporting attached databases yet, so schema_name is only allowed to be "temp"
	// or "main". No schema name means main database.
	if( !schema_name.empty() && schema_name != "main" && schema_name != "temp" )
		throw StatementError( "Attached databases are currently not supported" );
}

std::string CreateTriggerStatement::to_sql() const
{
	if( m_statements.empty() )
		throw StatementError( "Need statements to run on a trigger" );

	std::string ret( "create trigger " );

	if( ! m_is_overwrite )
		ret += "if not exists ";

	if( m_is_temp_db )
		ret += "temp.";
	else if( !m_schema_name.empty() )
		ret += m_schema_name + ".";

	ret += m_trigger_name;

	ret += whentype_strings.at(m_when) + signal_strings.at(m_signal);

	if( m_signal == eTriggerSignals::UPDATE && !m_column_names.empty() ) {
		ret += " on "
			+ std::accumulate( std::next( m_column_names.begin()), m_column_names.end(), m_column_names[0],
				[](std::string collector, const std::string& item) { return std::move( collector) + ", " + item; }
				);
	}

	ret += m_table_name;

	if( !m_condition.is_equal( EXPR_TRUE) )
		ret += m_condition.to_sql();

	ret += " begin "
		+  std::accumulate( std::next( m_statements.begin()), m_statements.end(), m_statements[0].get()->get_sql(),
				[](std::string collector, const std::unique_ptr<SQLiteStatement>& item) { return std::move( collector) + item.get()->get_sql(); }
			);
		+ " end ";

	return ret;
}


std::string SetSavepointTrans::get_traits_sql() const
{
	if( m_savepoint_name.empty() )
		throw StatementError( "No Savepoint name defined");

	return std::string( "SAVEPOINT " ) + m_savepoint_name + ';';
}

std::string UnsetSavepointTrans::get_traits_sql() const
{
	if( m_savepoint_name.empty() )
		throw StatementError( "No Savepoint name defined");

	return std::string( "RELEASE " ) + m_savepoint_name + ';';
}

std::string RollbackTrans::get_traits_sql() const
{
	std::string statement("ROLLBACK TRANSACTION");
	if( !m_savepoint_name.empty() )
		statement +=  std::string(" TO ") + m_savepoint_name;

	statement += ';';

	return statement;
}

/* explicit instantiations */
// template class DropStatement<DropTable>;
// template class DropStatement<DropIndex>;
// template class DropStatement<DropView>;
// template class DropStatement<DropTrigger>;

