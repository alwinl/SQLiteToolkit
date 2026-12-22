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

/**
 *  @file sqliteexpression.cc	Implementation of the expression class
 *
 *	Implements:
 *		Expression
 ******************************************************************/

#include "sqlitebuilder.h"	 // own header

Expression EXPR_TRUE( "TRUE" );
Expression EXPR_FALSE( "FALSE" );
Expression EXPR_NULL( "NULL" );
Expression EXPR_TIME( "CURRENT_TIME" );
Expression EXPR_DATE( "CURRENT_DATE" );
Expression EXPR_TIMESTAMP( "CURRENT_TIMESTAMP" );

// Logical operators
Expression& Expression::operator==(const Expression& rhs)
{
	if( rhs.m_value == "TRUE" )			// (expr == TRUE) ==> expr
		return *this;

	if( rhs.m_value == "FALSE" ) {
		if( m_value == "TRUE" ) {		// (FALSE == TRUE) ==> FALSE
			m_value = "FALSE";
			return *this;
		}

		if( m_value == "FALSE" ) {		// (FALSE == FALSE) ==> TRUE
			m_value = "TRUE";
			return *this;
		}

		m_value = "! (" + m_value + ")";
		return *this;
	}

	m_value = "(" + m_value + ") == (" + rhs.m_value + ")";
	return *this;
}

Expression& Expression::operator!=(const Expression& rhs)
{
	if( rhs.m_value == "FALSE" )		// (expr != FALSE)	==> expr
		return *this;

	if( rhs.m_value == "TRUE" ) {
		if( m_value == "TRUE" ) {		// (TRUE != TRUE) ==> FALSE
			m_value = "FALSE";
			return *this;
		}

		if( m_value == "FALSE" ) {
			m_value = "TRUE";			// (TRUE != FALSE) ==> TRUE
			return *this;
		}

		m_value = "! (" + m_value + ")";
		return *this;
	}

	m_value = "(" + m_value + ") != (" + rhs.m_value + ")";
	return *this;
}

Expression& Expression::operator!()
{
	if( m_value == "FALSE" ) {			// ( ! FALSE ) ==> TRUE
		m_value = "TRUE";
		return *this;
	}

	if( m_value == "TRUE" ) {			// ( ! TRUE ) ==> FALSE
		m_value = "FALSE";
		return *this;
	}

	m_value = "! (" + m_value + ")";
	return *this;
}

Expression& Expression::operator&&(const Expression& rhs)
{
	if( ( m_value == "FALSE" ) || ( rhs.m_value == "FALSE" ) ) {	// ( expr && FALSE ) ==> FALSE
		m_value = "FALSE";
		return *this;
	}

	if( m_value == "TRUE" ) {										// (TRUE && expr ) ==> expr
		m_value = rhs.m_value;
		return *this;
	}

	if( rhs.m_value == "TRUE" )										// ( expr && TRUE ) ==> expr
		return *this;

	m_value = "(" + m_value + ") and (" + rhs.m_value + ")";
	return *this;
}

Expression& Expression::operator||(const Expression& rhs)
{
	if( ( m_value == "TRUE" ) || ( rhs.m_value == "TRUE" ) ) {	// ( expr || TRUE ) ==> TRUE
		m_value = "TRUE";
		return *this;
	}

	if( m_value == "FALSE" ) {									// (FALSE || expr ) ==> expr
		m_value = rhs.m_value;
		return *this;
	}

	if( rhs.m_value == "FALSE" )								// (expr || FALSE ) ==> expr
		return *this;

	m_value = "(" + m_value + ") or (" + rhs.m_value + ")";
	return *this;
}

// Numeric operators
Expression& Expression::operator<(const Expression& rhs)
{
	m_value = "(" + m_value + ") < (" + rhs.m_value + ")";
	return *this;
}

Expression& Expression::operator<=(const Expression& rhs)
{
	m_value = "(" + m_value + ") <= (" + rhs.m_value + ")";
	return *this;
}

Expression& Expression::operator=(const Expression& rhs)
{
	m_value = rhs.m_value;
	return *this;
}

Expression& Expression::operator>=(const Expression& rhs)
{
	m_value = "(" + m_value + ") >= (" + rhs.m_value + ")";
	return *this;
}

Expression& Expression::operator>(const Expression& rhs)
{
	m_value = "(" + m_value + ") > (" + rhs.m_value + ")";
	return *this;
}

