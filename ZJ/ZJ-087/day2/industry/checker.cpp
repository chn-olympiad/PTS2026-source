#include <bits/stdc++.h>
using namespace std;
#define T 2
#define name string("industry")
#define samp
namespace zyc{
	#define rep(i,l,r) for(int i=(l);i<=(r);i++)
	#define req(i,l,r) for(int i=(l);i< (r);i++)
	#define per(i,r,l) for(int i=(r);i>=(l);i--)
	#define pb push_back
	const int N=3e4+10;
	mt19937 rndd(time(0));
	int rnd(int l,int r){
		return l+rndd()%(r-l+1);
	}
	int a[N];
	string gid(int i){
		if(i<10){
			string id="";
			id.pb(i+'0');
			return id;
		}
		string id="";
		id.pb(i/10+'0');
		id.pb(i%10+'0');
		return id;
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
		string cmd="./"+name;
		system(cmd.c_str());
		cmd="diff "+name+".out "+name+id+".ans -b -c";
		if(!system(cmd.c_str()))cerr<<"AC on task "+id<<'\n';
	}
	void g(){
		ofstream fout;
		fout.open((name+".in").c_str());
		fout<<0<<' '<<10<<'\n';
		int n=rnd(2,3e4);
		//~ cerr<<n;
		fout<<n<<'\n';
		req(i,0,n)a[i]=i,fout<<i<<' ';
		fout<<'\n';
		fout<<n<<'\n';
		per(i,n-1,0)fout<<a[i]<<' ';
		fout<<'\n';
		rep(t,1,8){
			fout<<n<<'\n';
			shuffle(a,a+n,rndd);
			req(i,0,n)fout<<a[i]<<' ';
			fout<<'\n';
		}
	}
	int main(){
		//~ system("g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static");
		#ifdef samp
		test(8);// #1
		test(9);// #2
		test(11);// #2
		test(12);// #2
		rep(i,1,T)test(i);
		return 0;
		#endif
		int x=0;
		while(++x){
			//~ getchar();
			g();
			string cmd="./"+name;
			system(cmd.c_str());
			cerr<<x<<'\n';
		}
		return 0;
	}
}


signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	
	zyc::main();
	
	return 0;
}
