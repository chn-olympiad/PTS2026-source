#include <bits/stdc++.h>
using namespace std;
const int N=205;
int c,T,n,k,flag=0,a[1000005];
string s,t,tmp,ans;

void dfs(int d,int ll){
	if(flag==1) return;
	if(d==ll){
		int f=0;
		for(int i=0;i<ll-(int)s.size()+1;i++){
			tmp=t.substr(i,(int)s.size());
			if(tmp==s){
				f=1;
				break;
			} 
		} 
		if(f==1){
			int cnt=0;
			for(int len=1;len<=ll;len++){
				for(int i=0;i<ll-len+1;i++){
					tmp=t.substr(i,len);
					if(tmp<s)  cnt++;
				}
			} 
			if(cnt==k){
				ans=t;
				flag=1;
				return;
			}
		} 

		return ;
	}
	t[d]='0';
	dfs(d+1,ll);
	if(flag==1) return;
	t[d]='1';
	dfs(d+1,ll); 
	if(flag==1) return;
} 
void f1(){
	t.resize(30);
	flag=0;
	for(int i=0;i<15;i++) t[i]='0';
	int xxx=0;
	for(int ll=s.size();ll<=15;ll++){
		dfs(0,ll);
		if(flag==1){
			xxx=ll;
			break;
		}
	}
	if(flag==0) cout<<"Impossible"<<endl;
	else{
		for(int i=0;i<xxx;i++) cout<<t[i];
		cout<<endl;
	}
}
void f2(){
	flag=0;
	int s=(1+n-2)*(n-2)/2;
	int len=max(n,(int)ceil((k+s)*1.0/(n-1)));
	int cnt=(n-1)*len-s;
//	cout<<cnt<<endl;
	if(cnt==k){
		for(int i=1;i<=len;i++) cout<<0;
		cout<<endl;
	}else{
		int add;
		for(add=0;add<=n;add++){
			cnt=(n-1)*(len+add)-s;
		//	cout<<"add cnt "<<add<<" "<<cnt<<endl;
			int sy=cnt-k,cc=(n-1)*n/2;
			if(sy<cc){
				for(int j=1;j<=n-1;j++){
					int r=min(n-1,len+add-j+1);
					if(r>=j){
						int ttt=(1+j)*j/2+j*(r-j);
						//cout<<ttt<<" "<<sy<<endl; 
						if(ttt==sy&&len+add-j>=n){
							a[j]=1;
							flag=1;
							break;
						} 
					}
				}
			}
			if(flag==1) break;
			if(sy==cc){
				flag=1;
				if(len+add-(n-1)>=n) a[n-1]=1;
				break;
			}
			if(flag==1) break;
			if(sy>cc){
				sy-=cc;
				for(int j=1;j<=n;j++){
					int frz=j+sy/j;
					if(sy%j==0&&sy/j<=n-2&&j+sy/j>=n-1&&(len+add-frz)>=n){
						a[j]=1;
						a[j+sy/j]=1;
						flag=1;
						break;
					} 
				}
			}
			if(flag==1) break;
		}
		if(flag==0) cout<<"Impossible"<<endl;
		else{
			for(int i=1;i<=len+add;i++) cout<<a[i],a[i]=0;
			cout<<endl;
//			cout<<endl;
//			cout<<len+add<<endl;
//			cout<<endl; 
		}
	}
	
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s;
		if(c==1||c==2||c==3) f1();
		else if(c==4||c==5||c==6) f2();
		else{
			cout<<"Impossible"<<endl;
		}
	}
	return 0;
}

