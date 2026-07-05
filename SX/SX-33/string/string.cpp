#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,cnt,f,cnt2;
string s,s1,s2,s3;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		f = 1;
		cin>>n>>k;
		cin>>s;
		if(s=="0"&&k>1){
			cout<<"Impossible"<<endl;
			continue;
		}
		cnt+=s.size();
		for(int i = 0;i<s.size();i++){
			s1 = s[i];
			for(int j = i+1;j<s.size();j++){
				s1 += s[j];
				if(s1<s)cnt++;
			}
		}
		if(cnt>k){
			cout<<"Impossible"<<endl;
			continue;
		}
		while(f){
			cnt2+=s3.size();
			for(int i = 0;i<s2.size();i++){
				s3 = s[i];
				for(int j = i+1;j<s2.size();j++){
					s3 += s[j];
					if(s3<s)cnt2++;
				}
			}
			if(cnt2==k){
				f = 0;
				cout<<s3<<endl;
			}
		}
	}

}
