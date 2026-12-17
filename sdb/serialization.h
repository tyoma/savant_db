#pragma once

#include "table.h"

#include <strmd/type_traits.h>

namespace sdb
{
	template <typename T, typename ConstructorT>
	struct table_wrapper
	{
		typedef table<T, ConstructorT> table_type;
		typedef typename table_type::const_iterator const_iterator;
		typedef typename table_type::const_reference const_reference;

		size_t size() const
		{	return table_.size();	}

		const_iterator begin() const
		{	return table_.begin();	}

		const_iterator end() const
		{	return table_.end();	}

		table_type &table_;
	};

	struct table_items_reader
	{
		template <typename T, typename ConstructorT>
		void prepare(table_wrapper<T, ConstructorT> &/*w*/, unsigned int /*count*/) const
		{	}

		template <typename ArchiveT, typename T, typename ConstructorT>
		void read_item(ArchiveT &archive, table_wrapper<T, ConstructorT> &w) const
		{
			auto r = w.table_.create();

			archive(*r);
			r.commit();
		}

		template <typename T, typename ConstructorT>
		void complete(table_wrapper<T, ConstructorT> &/*w*/) const
		{	}
	};
}

namespace strmd
{
	template <typename T, typename ConstructorT>
	struct type_traits< sdb::table_wrapper<T, ConstructorT> >
	{
		typedef container_type_tag category;
		typedef sdb::table_items_reader item_reader_type;
	};
}

namespace sdb
{
	template <typename ArchiveT, typename T, typename ConstructorT>
	void serialize(ArchiveT &archive, table<T, ConstructorT> &data)
	{
		table_wrapper<T, ConstructorT> w = {	data	};

		archive(w);
		archive(data._constructor);
	}

	template <typename ArchiveT, typename T>
	void serialize(ArchiveT &/*archive*/, default_constructor<T> &/*data*/)
	{	}
}
