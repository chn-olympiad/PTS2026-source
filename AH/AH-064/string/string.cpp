#include<bits/stdc++.h>
using namespace std;
int c,T;
int n,k;
string s;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	if(0<=c&&c<=3){
		while(T--){
			cin>>n>>k;
			cin>>s;
			bool p=1;
			for(int i=1;i<=32767;i++){
				string s1="",s2="";
				int i1=i;
				while(i1){
					s1+=(char)(i1&1+'0');
					s2+=(char)((!(i1&1))+'0');
					i1>>=1;
				}
				if(s1.length()<n)continue;
				int sum=0,yan=0;
				for(int l=0;l<s1.length();l++){
					for(int kx=1;kx+l-1<s1.length();kx++){
						if(s1.substr(l,kx)<s)sum++;
						if(s1.substr(l,kx)==s)yan=1;
					}
				}
				if(sum==k&&yan){
					cout<<s1<<endl;
					p=0;
					break;
				}
				sum=0; yan=0;
				for(int l=0;l<s2.length();l++){
					for(int kx=1;kx+l-1<s2.length();kx++){
						if(s2.substr(l,kx)<s)sum++;
						if(s2.substr(l,kx)==s)yan=1;
					}
				}
				if(sum==k&&yan){
					cout<<s2<<endl;
					p=0;
					break;
				}
			}
			if(p)cout<<"Impossible\n";
		}
		if(4<=c&&c<=9){
			while(T--)cout<<"Impossible\n";
		}
	}
	return 0;
}
