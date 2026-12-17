#pragma once

namespace sdb
{
	template <typename RecordHandleT>
	struct table_component
	{
		virtual ~table_component() {	}

		virtual void created(RecordHandleT /*record*/) {	}
		virtual void modified(RecordHandleT /*record*/) {	}
		virtual void removed(RecordHandleT /*record*/) {	}
		virtual void cleared() {	}
	};
}
