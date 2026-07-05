#include<iostream>
#include<string>
using namespace std;
int n,k;
int cc,t;
string a;
namespace all0{
	
	int calc(int st,int ed){
		return ((st+ed)*(ed-st+1))/2;
	}
	void did(){
		while(t--){
			cin>>n>>k;
			cin>>a;
			if(k<calc(2,n)){
				cout<<"Impossible1"<<endl;
				continue;
			}
			if(k==calc(2,n)){
				cout<<a<<endl;
				continue;
			}
			for(int i=n+1,ps=0;ps<=3000;++i){
				ps=((i+i-n+2)*(n-1))>>1;
				cout<<i<<' '<<ps<<endl;
				if(k==ps){
					for(int j=1;j<=i;++j){
						cout<<'0';
					}
					cout<<endl;
					goto skip;
				}
				if(ps>=k+calc(1,n-1)){
					
				}
			}
			cout<<"Impossible2"<<endl;
			skip:;
		}
	}
}

namespace sim{
	string b;
	int len;
	void tostr(int x){
		b="";
		for(int i=0;i<len;++i){
			if(1&x){
				b+="1";
			}
			else{
				b+="0";
			}
			x=x>>1;
		}
	}
	bool check(){
		for(int i=0;i<=len-n;++i){
			if(b.substr(i,n)==a) goto nxt;
		}
		return 0;
		nxt:
		int ans=0;
		for(int l=1;l<=len;++l){
			for(int i=0;i<=len-l;++i){
				string x=b.substr(i,l);
				if(x<a) ++ans;
				if(ans>k) return 0;
			}
		}
		if(ans==k) return 1;
		else return 0;
	}
	void did(){
//		tostr(10);
//		cout<<b;
		while(t--){
			cin>>n>>k;
			cin>>a;
			for(len=n;len<=15;++len){
				for(int i=0;i<(1<<len);++i){
//					cout<<to_string(i)<<endl;
					tostr(i);
//					cout<<b<<endl;
					if(check()){
						cout<<b<<endl;
						goto skip;
					}
				}
			}
			cout<<"Impossible"<<endl;
			skip:;
		}
	}	
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>cc>>t;
//	cc=5; 
	
	sim::did();
//	if(4<=cc && cc<=6){
//		all0::did();
//	} 
}
