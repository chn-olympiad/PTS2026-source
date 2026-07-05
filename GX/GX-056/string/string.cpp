#include<bits/stdc++.h>
using namespace std;
const int N = 205;
char s[N],ans[N];
int n,k,c,t;
bool isszero,issdone;
bool check2(int l,int r){
	for(int i=l;i<=r;i++){
		if(ans[i] == '0' && s[i-l] == '1')return true;
		if(ans[i] == '1' && s[i-l] == '0')return false;
	}
	if(r-l+1 < n)return true;
	return false;
}
bool check1(int nn){
	bool isitok = 0;
	for(int i=0;i<=nn-n+1;i++){
		isitok = 0;
		for(int j=i;j<i+n;j++){
			if(s[j-i] != ans[j]){
				isitok = 1;
				break;
			}
		}
		if(isitok == 0)break;
	}
	if(isitok == 1)return false;
	int cnt = 0;
	for(int i=0;i<=nn;i++){
		for(int j=0;j<=i;j++){
			if(check2(j,i))cnt++;
			if(cnt > k)return false;
		}
	}
	if(cnt < k)return false;
	return true;
}
void cnt01(int nowx,int lenthMax){
	if(nowx == lenthMax)return;
	if(issdone == 1)return;
	if(nowx >= n-1){
		if(check1(nowx-1) == 1){
			for(int i=0;i<nowx;i++){
				cout<<ans[i];
			}
			cout<<'\n';
			issdone = 1;
			return;
		}
	}
	ans[nowx] = '0';
	cnt01(nowx+1,lenthMax);
	ans[nowx] = '1';
	cnt01(nowx+1,lenthMax);
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		isszero = 1;
		issdone = 0;
		for(int i=0;i<n;i++){
			cin>>s[i];
			if(s[i] == '1'){
				isszero = 0;
			}
		}
		int cnt = (n+1) * (n/2);
		if(n%2 == 1)cnt += (n+1)/2;
		cnt--;
		if(isszero == 1 && cnt > k){
			cout<<"Impossible"<<'\n';
			continue;
		}
		else if(cnt == k){
			for(int i=0;i<n;i++)cout<<s[i];
			cout<<'\n';
			continue;
		}
		cnt01(0,15);
		if(issdone == 0){
			cout<<"Impossible"<<'\n';
			continue;
		}
	}

	return 0;
}
