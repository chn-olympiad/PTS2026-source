#include <bits/stdc++.h>
using namespace std;

#define name string("recollector")
#define T 7

namespace zyc{
	#define rep(i,l,r) for(int i=(l);i<=(r);i++)
	#define req(i,l,r) for(int i=(l);i< (r);i++)
	#define per(i,r,l) for(int i=(r);i>=(l);i--)
	#define pb push_back
	typedef long long ll;
	
	string gid(int i){
		string s="";
		while(i){
			s.pb(i%10+'0');
			i/=10;
		}
		reverse(s.begin(),s.end());
		return s;
	}
	void copy(string id){
		ifstream fin;
		ofstream fout;
		fin.open((name+id+".in").c_str());
		fout.open((name+".in").c_str());
		string s;
		while(getline(fin,s))fout<<s<<'\n';
		fin.close();
		fout.close();
	}
	void test(int i){
		getchar();
		string id=gid(i);
		copy(id);
		system(("./"+name).c_str());
		string x="diff "+name+".out "+name+id+".ans -b -c";
		if(!system(x.c_str()))cerr<<"AC on task "+id+"\n";
	}
	
	int main(){
		rep(i,1,T)test(i);
		
		return 0;
	}
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	
	zyc::main();
	
	return 0;
}
