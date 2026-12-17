#pragma once

#include <algorithm>
#include <cstdint>
#include <tuple>
#include <utility>
#include <vector>

namespace sdb
{
	namespace tests
	{
		struct plural_
		{
			template <typename T>
			std::vector<T> operator +(const T &rhs) const
			{	return std::vector<T>(1, rhs);	}
		} const plural;

		template <typename T>
		inline std::vector<T> operator +(std::vector<T> lhs, const T &rhs)
		{	return lhs.push_back(rhs), lhs;	}

		struct key_first
		{
			template <typename P>
			typename P::first_type operator ()(const P &record) const
			{	return record.first;	}

			template <typename IndexT, typename P>
			void operator ()(IndexT &, P &record, const typename P::first_type &key) const
			{	record.first = key;	}
		};

		struct key_second
		{
			template <typename P>
			typename P::second_type operator ()(const P &record) const
			{	return record.second;	}

			template <typename IndexT, typename P>
			void operator ()(IndexT &, P &record, const typename P::second_type &key) const
			{	record.second = key;	}
		};

		template <int n>
		struct key_n
		{
			template <typename T>
			typename std::tuple_element<n, T>::type operator ()(const T &record) const
			{	return std::get<n>(record);	}
		};

		template <int n>
		struct key_n_gen
		{
			template <typename T>
			typename std::tuple_element<n, T>::type operator ()(const T &record) const
			{	return std::get<n>(record);	}

			template <typename IndexT, typename T>
			void operator ()(IndexT &, T &record, const typename std::tuple_element<n, T>::type &key) const
			{	std::get<n>(record) = key;	}
		};

		class vector_adapter
		{
		public:
			vector_adapter()
				: ptr(0)
			{	}

			void write(const void *buffer_, std::size_t size)
			{
				const auto b = static_cast<const std::uint8_t *>(buffer_);

				buffer.insert(buffer.end(), b, b + size);
			}

			void read(void *buffer_, std::size_t size)
			{
				std::copy_n(&buffer[ptr], size, static_cast<std::uint8_t *>(buffer_));
				ptr += size;
			}

			void skip(std::size_t size)
			{	ptr += size;	}

			void rewind(std::size_t pos = 0);
			std::size_t end_position() const;

		public:
			std::size_t ptr;
			std::vector<std::uint8_t> buffer;
		};



		template <typename TableT, typename T>
		inline typename TableT::const_iterator add_record(TableT &table_, const T &object)
		{
			auto r = table_.create();

			*r = object;
			r.commit();
			return r;
		}

		template <typename TableT, typename ContainerT>
		inline std::vector<typename TableT::const_iterator> add_records(TableT &table_, const ContainerT &objects)
		{
			std::vector<typename TableT::const_iterator> iterators;

			for (auto i = std::begin(objects); i != std::end(objects); ++i)
				iterators.push_back(add_record(table_, *i));
			return iterators;
		}
	}
}

