//GZ-029 贵阳市南明区李端棻中学 向一坤 
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
//priority_queue<int> q;
int C,T;
int n,k;
string s;

//测试点1-3
queue<string> q;
bool check(string ss){
	int cnt=0;
	for(int j=0;j<ss.size();j++) for(int k1=1;j+k1-1<ss.size();k1++) if(ss.substr(j,k1)<s) cnt++;
	if(cnt==k) return 1;
	return 0;
}
void bfs(){
	while(q.size()) q.pop();
	q.push(s);
	while(q.size()){
		string ss=q.front();q.pop();
		if(ss.size()>15){
			printf("Impossible\n");return ;
		}
		if(check(ss)){
			cout<<ss<<'\n';return ;
		}
		q.push(ss+'0');q.push(ss+'1');q.push('0'+ss);q.push('1'+ss);
	}
}
void C_1_3(){
	bfs();
}
//测试点1-3

//测试点4-6
int ans[3007],ok=0;bool vis[5009];string ans46="";
void dfs(int kk,int mxx,string s){
	if(ok||vis[kk]||kk<0) return ;
	vis[kk]=1;
	if(kk==0){
		ok=1;ans46=s.substr(0,s.size()-1);
	}
	for(int i=mxx;i>=1;i--){
		string ss="1";
		for(int j=1;j<=i;j++) ss="0"+ss;
		dfs(kk-ans[i],i,s+ss);
	}
}
void C_4_6(){
	memset(ans,0,sizeof(ans));memset(vis,0,sizeof(vis));ok=0,ans46="";
	int i=2;ans[1]=1;
	for(;i<=n&&ans[i-1]<k;i++) ans[i]=i*(i+1)/2-1;//,printf("%d %d, ",i,ans[i]);
	if(i==n+1) for(i=n+1;ans[i-1]<k;i++) ans[i]=(2*i-n+2)*(n-1)/2;
	
	else{
		printf("Impossible\n");return ;
	}
	ans[i]=(2*i-n+2)*(n-1)/2;
	//printf("f334=%d f4=%d f335=%d f3=%d f1=%d \n",ans[334],ans[4],ans[335],ans[3],ans[1]);
	dfs(k,i,"");
	if(ok) cout<<ans46<<'\n';
	else printf("Impossible\n");
	return ;
}
//测试点4-6

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--){
		scanf("%d%d",&n,&k);
		cin>>s;
		if(s=="0"){
			printf("Impossible\n");
			continue;
		}
		if(C>=1&&C<=3) C_1_3();
		else if(C>=4&&C<=6) C_4_6();
		else printf("Impossible\n");
	}
	return 0;
}
