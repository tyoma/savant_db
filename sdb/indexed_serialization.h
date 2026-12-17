#pragma once

#include "integrated_index.h"

#include <strmd/type_traits.h>

namespace strmd
{
	template <typename StreamT, typename PackerT, int static_version> class deserializer;
}

namespace sdb
{
	namespace scontext
	{
		template <typename K, typename InnerT>
		struct indexed_by
		{
			InnerT inner;
		};

		template <typename K>
		struct indexed_by<K, void>
		{
		};
	}

	struct indexed_items_reader
	{
		template <typename ContainerT>
		void prepare(ContainerT &/*data*/, size_t /*count*/)
		{	}

		template <typename ArchiveT, typename U, typename K, typename CtxT>
		void read_item(ArchiveT &archive, immutable_unique_index<U, K> &index, CtxT &context) const
		{
			typename immutable_unique_index<U, K>::key_type key;

			archive(key);

			auto rec = index[key];
			archive(*rec, context);
			rec.commit();
		}

		template <typename ContainerT>
		void complete(ContainerT &/*data*/)
		{	}
	};

	template <typename S, typename P, int v, typename T, typename C, typename K, typename I>
	inline void serialize(strmd::deserializer<S, P, v> &archive, table<T, C> &data, scontext::indexed_by<K, I> &context)
	{
		archive(unique_index(data, K()), context);
		data.invalidate();
	}

	template <typename ArchiveT, typename T, typename C, typename K, typename I>
	inline void serialize(ArchiveT &/*archive*/, table<T, C> &/*data*/, scontext::indexed_by<K, I> &/*context*/)
	{	throw 0;	}
}

namespace strmd
{
	template <typename U, typename K>
	struct type_traits< sdb::immutable_unique_index<U, K> >
	{
		typedef container_type_tag category;
		typedef sdb::indexed_items_reader item_reader_type;
	};
}
