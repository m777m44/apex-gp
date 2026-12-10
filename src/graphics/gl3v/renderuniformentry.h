/************************************************************************/
/*                                                                      */
/* This file is part of Heroes Car.                                         */
/*                                                                      */
/* Heroes Car is free software: you can redistribute it and/or modify       */
/* it under the terms of the GNU General Public License as published by */
/* the Free Software Foundation, either version 3 of the License, or    */
/* (at your option) any later version.                                  */
/*                                                                      */
/* Heroes Car is distributed in the hope that it will be useful,            */
/* but WITHOUT ANY WARRANTY; without even the implied warranty of       */
/* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the        */
/* GNU General Public License for more details.                         */
/*                                                                      */
/* You should have received a copy of the GNU General Public License    */
/* along with Heroes Car.  If not, see <http://www.gnu.org/licenses/>.      */
/*                                                                      */
/************************************************************************/

#ifndef _RENDERUNIFORMENTRY
#define _RENDERUNIFORMENTRY

#include "renderuniformvector.h"
#include "stringidmap.h"

struct RenderUniformBase
{
	RenderUniformBase() {}
	RenderUniformBase(const float * newData, int dataSize) : data(newData, dataSize) {}
	RenderUniformBase(const std::vector <float> & newdata) : data(newdata) {}
	RenderUniformBase(const RenderUniformVector <float> & newdata) : data(newdata) {}

	RenderUniformVector <float> data;
};

struct RenderUniformEntry : public RenderUniformBase
{
	RenderUniformEntry() {}
	RenderUniformEntry(StringId newName, const float * newData, int dataSize) :
		RenderUniformBase(newData, dataSize), name(newName) {}

	StringId name;
};

#endif
