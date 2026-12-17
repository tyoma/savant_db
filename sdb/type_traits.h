#pragma once

#include <type_traits>

namespace sdb
{
	template <typename F, typename Arg1T>
	struct result
	{
		typedef decltype((*static_cast<F *>(nullptr))(*static_cast<Arg1T *>(nullptr))) type_rcv;
		typedef typename std::remove_reference<type_rcv>::type type_cv;
		typedef typename std::remove_cv<type_cv>::type type;
	};
}
