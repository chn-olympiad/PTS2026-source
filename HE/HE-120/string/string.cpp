#include<bits/stdc++.h>
using namespace std;
int ct,T,n,k;
string s,t;
inline void solve(){
	cin>>n>>k>>s;
	for (int i=1;i<=15;i++){
		for (int j=0;j<(1<<i);j++){
			t="";
			for (int l=1;l<=i;l++)
				t+=(j>>(l-1)&1)^48;
			for (int x=0;x+n-1<i;x++){
				bool flag=true;
				for (int y=0;y<n;y++)
					if (t[x+y]!=s[y]){
						flag=false;
						break;
					}
				if (!flag) continue;
//				cout<<t<<'\n';
				int cnt=0;
				for (int l=0;l<i;l++){
					for (int r=l;r<i;r++){
						string str="";
						for (int p=l;p<=r;p++) str+=t[p];
						for (int p=0;p<(int)min(str.size(),s.size());p++)
							if (str[p]<s[p]) goto tru;
							else if (str[p]>s[p]) goto fal;
						if (str.size()>=s.size()) goto fal;
						tru:;
						++cnt;
//						cout<<"tru "<<l<<' '<<r<<'\n'<<str<<'\n';
						fal:;
					}
				}
//				cout<<cnt<<'\n';
				if (cnt==k){
					for (int l=0;l<i;l++)
						cout<<t[l];cout<<'\n';
					return;
				}else break;
			}
		}
	}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>ct>>T;
	while (T--) solve();
	return 0;
}
//0 5
//1 1
//1
//1 1
//0
//3 9
//101
//4 17
//1100
//4 20
//1100


//0 2
//1 1
//1
//1 1
//0

//0 1
//3 9
//101
