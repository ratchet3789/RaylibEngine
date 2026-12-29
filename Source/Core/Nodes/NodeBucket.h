//
// Created by addic on 2026/12/09.
//

#ifndef SHOOTER_RAYLIB_NODEBUCKET_H
#define SHOOTER_RAYLIB_NODEBUCKET_H

#include <unordered_map>

#include "Node.h"
#include "Tools/VectorDyn.h"

#define SINGLETON(T) \
	private: \
		T() = default; \
		~T() = default; \
	public: \
		T(const T&) = delete; \
		T& operator=(const T&) = delete; \
		T(T&&) = delete; \
		T& operator=(T&&) = delete; \
	static T& GetInstance() \
	{ \
		static T Instance; \
		return Instance; \
	} \
	private:

class NodeBucket
{
	SINGLETON(NodeBucket)

	std::unordered_map<const char*, ArrayDyn<Node*>> Bucket;

	void Register(Node* Node, bool BucketInheritence)
	{
		const TypeInfo* TI = Node->GetType();

		if (Node->GetBucketID() != 0 && Bucket[TI->Name].Count() > 0)
		{
			//if ()
			// Lookup to ensure!
			//if (std::find())
		}

		int id = Bucket[TI->Name].Count();
		Node->RegisterNodeBucket(id);
		Bucket[TI->Name].AddToTail(Node);
	}

	void Unregister(Node* Node, bool BucketInheritence)
	{

	}

	template<typename T>
	T& GetFirstNode()
	{
return nullptr;
	}

	std::vector<Node*>& GetAllNodesOfT()
	{

	}

};


#endif //SHOOTER_RAYLIB_NODEBUCKET_H