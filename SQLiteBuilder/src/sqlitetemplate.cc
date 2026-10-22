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
 *
 *
 */

/**
 *  @file sqlitetemplate.cpp	Implementation of used templates
 *
 *	This file is in two parts.
 *	1	We define the implementation of the projects templates
 *	2	We explicitly instantiate templates used in the project
 *
 *	Motivation to explicitly instantiate templates here.
 *
 *  If we don't, the compiler will not have access to the implementation
 *  when compiling a source file which uses a template and thus can not
 *	instantiate the template.
 *	And without an instantiated template the linker will complain.
 *
 *	Solution: we explicitly instantiate the needed templates here.
 *
 ******************************************************************/

#include "SQLiteBuilder.h"	 // own header

#include <sstream>

/* Part 1 */

/**
 * \brief This template emulates LISP's fold-left function
 */
template<typename T> std::string fold_left( std::vector<T> array, std::string joiner )
{
	if( array.empty() )
		return "";

	std::ostringstream ost;
	auto iter = array.begin();

	ost << std::string( *iter );
	for( iter++; iter != array.end(); iter++ )
		ost << joiner << std::string( *iter );

	return ost.str();
}

/* Part 2 */
template std::string fold_left<std::string>( std::vector<std::string> array, std::string joiner );
template std::string fold_left<SingleJoinSource>( std::vector<SingleJoinSource> array, std::string joiner );
// template std::string fold_left<ColumnDef>( std::vector<ColumnDef> array, std::string joiner );

