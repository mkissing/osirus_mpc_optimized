#pragma once

#include <map>
#include <memory>
#include <vector>

#include "types.h"

namespace dsp56k
{
	class JitBlockRuntimeData;
	class Jit;

	struct JitCacheEntry
	{
		using SingleOpMap = std::map<uint64_t, JitBlockRuntimeData*>;
		using SingleOpMapIt = SingleOpMap::iterator;

		JitCacheEntry() = default;
		JitCacheEntry(const JitCacheEntry&) = delete;
		JitCacheEntry(JitCacheEntry&& _e) noexcept
		{
			block = _e.block;
			singleOpCache = _e.singleOpCache;
			_e.block = nullptr;
			_e.singleOpCache = nullptr;
		}

		JitCacheEntry& operator = (const JitCacheEntry&) = delete;
		JitCacheEntry& operator = (JitCacheEntry&&) = delete;

		~JitCacheEntry()
		{
			delete singleOpCache;
		}

		SingleOpMapIt findSingleOp(const uint64_t _key) const
		{
			if(!singleOpCache)
				return {};

			return singleOpCache->find(_key);
		}

		bool containsSingleOp(const uint64_t _key) const
		{
			return singleOpCache != nullptr && singleOpCache->find(_key) != singleOpCache->end();
		}

		void removeSingleOp(const SingleOpMapIt& _it)
		{
			if(!singleOpCache)
				return;
			singleOpCache->erase(_it);
		}

		void addSingleOp(const uint64_t _key, JitBlockRuntimeData* _block)
		{
			if(!singleOpCache)
				singleOpCache = new SingleOpMap();
			singleOpCache->insert(std::make_pair(_key, _block));
		}

		bool isValid(const SingleOpMapIt& _it) const
		{
			return singleOpCache != nullptr && _it != singleOpCache->end();
		}

		JitBlockRuntimeData* block = nullptr;
		SingleOpMap* singleOpCache = nullptr;
	};

	// Block metadata is sparse across program addresses and DSP modes. Only the
	// separate function table used by generated code must remain contiguous.
	class JitCache final
	{
		static constexpr size_t pageSize = 256;
		std::vector<std::unique_ptr<JitCacheEntry[]>> pages;
		size_t length = 0;
	public:
		size_t size() const { return length; }

		void resize(size_t count)
		{
			assert(count >= length);
			pages.resize((count + pageSize - 1) / pageSize);
			length = count;
		}

		const JitCacheEntry& operator[](size_t pc) const
		{
			assert(pc < length);
			const auto& page = pages[pc / pageSize];
			if (page) return page[pc % pageSize];
			static const JitCacheEntry empty;
			return empty;
		}

		JitCacheEntry& edit(size_t pc)
		{
			assert(pc < length);
			auto& page = pages[pc / pageSize];
			if (!page) page = std::make_unique<JitCacheEntry[]>(pageSize);
			return page[pc % pageSize];
		}

		template<typename F> void forEachAllocated(F visit)
		{
			for (const auto& page : pages)
				if (page)
					for (size_t i = 0; i < pageSize; ++i)
						visit(page[i]);
		}

		size_t allocatedPages() const
		{
			size_t count = 0;
			for (const auto& page : pages) if (page) ++count;
			return count;
		}

		size_t allocatedBytes() const
		{
			return pages.capacity() * sizeof(pages[0]) + allocatedPages() * pageSize * sizeof(JitCacheEntry);
		}
	};
}
