//GZ-021 遵义市南白中学 卢杰子豪
#include"perm.h"
#include<map>
#include<unordered_set>

namespace _perm_
{
	std::map<std::pair<int,int>,int> memory;
	void init()
	{
		memory.clear();
	}
	int query(int l, int r)
	{
		auto it(memory.find({l,r}));
		if(it!=memory.end())
			return it->second;
		
		return memory[{l,r}]=::query(l,r);
	}
}
void init(int c, int t){}

int find_zero(int l,int r)
{
	if(l==r)
		return l;
	auto mid((l+r)>>1);
	if(_perm_::query(l,mid))
		return find_zero(l,mid);
	return find_zero(1+mid,r);
}

//error code: -1
int find_left(int l,int r,int target,int l_q,int r_q,bool ischeck=true)
{
	if(ischeck&&_perm_::query(l_q,r)==target)
		return -1;
	if(l_q==r_q)
		return l_q;
	auto mid((l_q+r_q)>>1);
	auto result(find_left(l,r,target,mid+1,r_q));
	if(result!=-1)
		return result;
	return find_left(l,r,target,l_q,mid,false);
}
int find_right(int l,int r,int target,int l_q,int r_q,bool ischeck=false)
{
	if(ischeck&&_perm_::query(l,r_q)==target)
		return -1;
	if(l_q==r_q)
		return l_q;
	auto mid((l_q+r_q)>>1);
	auto result(find_right(l,r,target,l_q,mid,true));
	if(result!=-1)
		return result;
	return find_right(l,r,target,mid+1,r_q);
}

std::vector<int> perm(int n)
{
	_perm_::init();
	
	auto end(n);
	std::vector<int> res(n--,-1);
	
	//undefined pos list
	std::unordered_set<int> set;
		
	//find zero
	auto zero(find_zero(0,n));
	res[zero]=0;
	
	//find others
	auto l(zero),r(zero);
	int target(1),target_pos;
	
	while(target!=end)
	{
		if((target_pos=find_left(l,r,target,0,l-1))!=-1)
		{
			res[target_pos]=target;
			while(--l!=target_pos)
				set.insert(l);
			auto ntarget(_perm_::query(l,r));
			while(++target!=ntarget)
			{
				res[*set.begin()]=target;
				set.erase(set.begin());
			}
		}
		else
		{
			target_pos=find_right(l,r,target,r+1,n);
			res[target_pos]=target;
			while(++r!=target_pos)
				set.insert(r);
			auto ntarget(_perm_::query(l,r));
			while(++target!=ntarget)
			{
				res[*set.begin()]=target;
				set.erase(set.begin());
			}
		}
	}
	
	return res;
}

//终于Pass了！ 
