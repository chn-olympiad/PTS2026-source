#include <bits/stdc++.h>
using namespace std;

#define name string("night")
#define T 5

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
	bool YNcheck(string id){
		ifstream fin;
		ifstream ain;
		fin.open((name+id+".ans").c_str());
		ain.open((name+".out").c_str());
		string s,f="",a="";
		while(getline(fin,s))if(!isdigit(s[0]))f+=s;
		while(getline(ain,s))if(!isdigit(s[0]))a+=s;
		fin.close();
		ain.close();
		if(f==a)return 1;
		return 0;
	}
	void test(int i){
		getchar();
		string id=gid(i);
		copy(id);
		system("./night");
		cerr<<"YNcheck:";
		if(YNcheck(id))cerr<<"passed\n";
		else{cerr<<"WAAAAAAAAAAAAAAAA!\n";return;}
		system("./checker night.in night.out");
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
