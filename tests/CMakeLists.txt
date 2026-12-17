cmake_minimum_required(VERSION 3.13)

add_compile_options(-g)

add_library(savant_db.tests SHARED
	AggregationTests.cpp
	ImmutableIndexTests.cpp
	IndexedSerializationTests.cpp
	IntegratedIndexTests.cpp
	JoiningTests.cpp
	OrderedIndexTests.cpp
	SignalBaseTests.cpp
	SignalBaseTests.cpp
	TableSerializationTests.cpp
	TableTests.cpp
)
target_link_libraries(savant_db.tests savant_db strmd)
