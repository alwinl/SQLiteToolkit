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
 *  @file sqliteexpression.cpp	Implementation of the expression class
 *
 *
 *	Implements:
 *		Expression
 ******************************************************************/

#include "SQLStatementBuilder.h"	 // own header

using namespace std;

Expression EXPR_TRUE( "true" );
Expression EXPR_FALSE( "false" );
Expression EXPR_NULL( "NULL" );
Expression EXPR_TIME( "CURRENT_TIME" );
Expression EXPR_DATE( "CURRENT_DATE" );
Expression EXPR_TIMESTAMP( "CURRENT_TIMESTAMP" );

/** class Expression */

Expression::Expression(                            ) : m_value( "true" ) {}
Expression::Expression( const Expression& rhs      ) : m_value( rhs.m_value ) {}
Expression::Expression( double double_literal      ) : m_value( to_string<double>( double_literal ) ) {}
Expression::Expression( int int_literal            ) : m_value( to_string<int>( int_literal ) ) {}
Expression::Expression( unsigned long int_literal  ) : m_value( to_string<unsigned long>( int_literal ) ) {}
Expression::Expression( unsigned short int_literal ) : m_value( to_string<unsigned short>( int_literal ) ) {}
Expression::Expression( std::string string_literal ) : m_value( string_literal ) {}
Expression::Expression( const char * string_literal) : m_value( string_literal ) {}

Expression::~Expression() {}


bool Expression::is_equal(const Expression& rhs) const
	{ return m_value == rhs.m_value; }

Expression::operator std::string() const
	{ return m_value; }


// Logical operators
Expression& Expression::operator==(const Expression& rhs)
{
	if( rhs.m_value == "true" )			// (expr == true) ==> expr
		return *this;

	if( rhs.m_value == "false" ) {
		if( m_value == "true" ) {		// (false == true) ==> false
			m_value = "false";
			return *this;
		}

		if( m_value == "false" ) {		// (false == false) ==> true
			m_value = "true";
			return *this;
		}

		string temp = "! (" + m_value + ")";
		m_value = temp;
		return *this;
	}

	string temp( "(" + m_value + ") == (" + rhs.m_value + ")" );
	m_value = temp;
	return *this;
}

Expression& Expression::operator!=(const Expression& rhs)
{
	if( rhs.m_value == "false" )		// (expr != false)	==> expr
		return *this;

	if( rhs.m_value == "true" ) {
		if( m_value == "true" ) {		// (true != true) ==> false
			m_value = "false";
			return *this;
		}

		if( m_value == "false" ) {
			m_value = "true";			// (true != false) ==> true
			return *this;
		}

		string temp = "! (" + m_value + ")";
		m_value = temp;
		return *this;
	}

	string temp( "(" + m_value + ") != (" + rhs.m_value + ")" );
	m_value = temp;
	return *this;
}

Expression& Expression::operator!()
{
	if( m_value == "false" ) {			// ( ! false ) ==> true
		m_value = "true";
		return *this;
	}

	if( m_value == "true" ) {			// ( ! true ) ==> false
		m_value = "false";
		return *this;
	}

	string temp = "! (" + m_value + ")";
	m_value = temp;
	return *this;
}

Expression& Expression::operator&&(const Expression& rhs)
{
	if( ( m_value == "false" ) || ( rhs.m_value == "false" ) ) {	// ( expr && false ) ==> false
		m_value = "false";
		return *this;
	}

	if( m_value == "true" ) {										// (true && expr ) ==> expr
		m_value = rhs.m_value;
		return *this;
	}

	if( rhs.m_value == "true" )										// ( expr && true ) ==> expr
		return *this;

	string temp = "(" + m_value + ") and (" + rhs.m_value + ")";
	m_value = temp;

	return *this;
}

Expression& Expression::operator||(const Expression& rhs)
{
	if( ( m_value == "true" ) || ( rhs.m_value == "true" ) ) {	// ( expr || true ) ==> true
		m_value = "true";
		return *this;
	}

	if( m_value == "false" ) {									// (false || expr ) ==> expr
		m_value = rhs.m_value;
		return *this;
	}

	if( rhs.m_value == "false" )								// (expr || false ) ==> expr
		return *this;

	string temp = "(" + m_value + ") or (" + rhs.m_value + ")";
	m_value = temp;

	return *this;
}

// Numeric operators
Expression& Expression::operator<(const Expression& rhs)
{
	string temp( "(" + m_value + ") < (" + rhs.m_value + ")" );
	m_value = temp;
	return *this;
}

Expression& Expression::operator<=(const Expression& rhs)
{
	string temp( "(" + m_value + ") <= (" + rhs.m_value + ")" );
	m_value = temp;
	return *this;
}

Expression& Expression::operator=(const Expression& rhs)
{
	m_value = rhs.m_value;
	return *this;
}

Expression& Expression::operator>=(const Expression& rhs)
{
	string temp( "(" + m_value + ") >= (" + rhs.m_value + ")" );
	m_value = temp;
	return *this;
}

Expression& Expression::operator>(const Expression& rhs)
{
	string temp( "(" + m_value + ") > (" + rhs.m_value + ")" );
	m_value = temp;
	return *this;
}

