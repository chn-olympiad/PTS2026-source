#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,ycl[2009],bb[2009],cnt,ans;
char b[209];
bool a[209],ck[19],fans;
int check(int len){
	int sumax=0,cntt=0;
	for(int i=1;i<=len;++i){
		int sum=0;
		while(a[sum+1]==ck[sum+i]&&sum+1<=n)sum++;
		sumax=max(sum,sumax);
	}
	if(sumax!=n)return -1;
	for(int l=1;l<=len;++l){
		bool yon=0;
		for(int r=l;r<=len;++r){
			if(yon)cntt++;
			else if(r-l+1<=n){
				if(ck[r]==0&&a[r-l+1]==1)cntt++,yon=1;
				else if(ck[r]==a[r-l+1]&&r-l+1<n)cntt++;
				else break;
			}
			else break;
		}
	}
	return cntt;
}
void getans(int len,int cur){
	if(fans)return;
	if(cur==len+1){
		/*for(int i=1;i<=len;++i){
			cout<<ck[i];
		}
		cout<<" "<<check(len);
		cout<<"\n";*/
		if(check(len)==k){
			fans=1;
			for(int i=1;i<=len;++i){
				cout<<ck[i];
			}
			cout<<"\n";
		}
		return;
	}
	ck[cur]=0;
	getans(len,cur+1);
	ck[cur]=1;
	getans(len,cur+1);
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>t;
	for(int tt=1;tt<=t;++tt){
		cin>>n>>k;
		//cout<<"\n"<<tt<<" "<<n<<" "<<k<<"\n";
		for(int i=1;i<=n;++i){
			cin>>b[i];
			if(b[i]=='1')a[i]=1;
			else a[i]=0;
		}
		if(c>=4&&c<=6){
			queue<int>sv[2009];
			for(int i=0;i<=k;++i){
				bb[i]=1145141919;
			}
			for(int i=1;;++i){
				if(i>=n)ycl[i]=((2*i-n+2)*(n-1))/2;
				else ycl[i]=((i+1)*i)/2;
				if(ycl[i]>k)break;
				cnt=i;
			}
			if(cnt<n){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=n;i<=cnt;++i){
				bb[ycl[i]]=i;
				sv[ycl[i]].push(i);
			}
			for(int i=0;i<=k;++i){
				if(bb[i]==1145141919)continue;
				for(int j=1;j<=cnt&&i+ycl[j]<=k;++j){
					if(bb[i+ycl[j]]>bb[i]+1+j){
						bb[i+ycl[j]]=bb[i]+1+j;
						sv[i+ycl[j]]=sv[i];
						sv[i+ycl[j]].push(j);
					}
					//bb[i+ycl[j]]=min(bb[i+ycl[j]],bb[i]+1+j);
				}
			}
			//for(int i=0;i<=k;++i){
			//	cout<<i<<" "<<bb[i]<<"\n";
			//}
			/*for(int i=1;i<=cnt;++i){
				cout<<i<<" "<<ycl[i]<<"\n";
			}*/
			//cout<<cnt<<" ";
			if(bb[k]!=1145141919){
				//cout<<bb[k]<<"\n";
				while(!sv[k].empty()){
					int cur=sv[k].front();
					sv[k].pop();
					for(int i=1;i<=cur;++i)cout<<0;
					if(!sv[k].empty())cout<<1;
				}
				cout<<"\n";
			}
			else cout<<"Impossible\n";
		}
		else if(c>=1&&c<=3){
			fans=0;
			for(int i=n;i<=15;++i){
				getans(i,1);
				if(fans){
					break;
				}
			}
			if(!fans)cout<<"Impossible\n";
		}
		else cout<<"Impossible\n";
	}
	return 0;
}
