#include<bits/stdc++.h>
using namespace std;
const int N=55;
string s,ans;int n,k;
bool bf(int len){
	if(!len){
		if(ans.find(s)!=ans.npos){
//			cerr<<"NT "<<ans<<" is ok1\n";
			int cnt=0;
			for(int i=0;i<ans.size();i++){
				string ss;
				for(int j=i;j<ans.size();j++){
					ss.push_back(ans[j]);
					if(ss<s) cnt++;
				}
			}
//			cerr<<"EC "<<cnt<<"\n";
			if(cnt==k){
				return true;
			}
		}
		return false;
	}
	ans.push_back('0');
	if(bf(len-1)) return true;
	ans.pop_back(),ans.push_back('1');
	if(bf(len-1)) return true;
	return ans.pop_back(),false;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(nullptr);
	int Cid,Tsk;cin>>Cid>>Tsk;
	while(Tsk--){
		cin>>n>>k>>s;
		ans="";
		for(int i=n;i<=15;i++){
			if(bf(i)){
				cout<<ans<<"\n";
				goto finl;
			}
		}
		cout<<"Impossible\n";
		finl:;
	}
}
/*
A: 纯暴力
B: 若内部的真字串数量已经大于 k，无解，否则我们可以考虑这样构造
即如果只通过添加 0 就可以使得子串数量等于 k，那么最好，否则我们需要
添加 1，具体来讲，我们会构成 0000100010000000 这种情况，每一段内长度小于 n
的 0 拼起来都小于 s，有个天真的贪心想法，即加 0 加到越界，然后加个 1 再加 0
不知道对不对，试试呗 看来我们需要使用 DP 法 
但是接下来的都不容易 DP 了，我们考虑就拿走 30 分然后倒闭 
但是情况 B 他的可能串场是 O(k) 的，然后 C 的可能串场是 sqrtk 级别但是不容易 DP
我们待会再来看吧 
*/