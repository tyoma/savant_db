#pragma once

#include "type_traits.h"

#include <utility>

namespace sdb
{
	template <typename U, typename F>
	class transform_iterator
	{
	public:
		typedef typename U::iterator_category iterator_category;
		typedef typename U::difference_type difference_type;
		typedef typename result<F, U>::type_rcv value_type;
		typedef typename std::remove_reference<value_type>::type &const_reference;
		typedef typename std::remove_reference<value_type>::type &reference;
		typedef typename std::remove_reference<value_type>::type *pointer;

	public:
		transform_iterator(U from = U(), F transform = F())
			: _underlying(from), _transform(transform)
		{	}

		const_reference operator *() const
		{	return _transform(_underlying);	}

		pointer operator ->() const
		{	return &**this;	}

		transform_iterator &operator ++()
		{	return ++_underlying, *this;	}

		transform_iterator &operator --()
		{	return --_underlying, *this;	}

		transform_iterator operator ++(int)
		{	return transform_iterator(_underlying++, _transform);	}

		bool operator ==(const transform_iterator &rhs) const
		{	return _underlying == rhs._underlying;	}

		bool operator !=(const transform_iterator &rhs) const
		{	return _underlying != rhs._underlying;	}

		U underlying() const
		{	return _underlying;	}

	private:
		U _underlying;
		F _transform;
	};
}
