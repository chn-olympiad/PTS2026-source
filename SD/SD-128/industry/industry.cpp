#include<cstdio>
#include<vector>
#include<algorithm>
using namespace std;
const int N=1e5+5;
int tc,n,m,rt,cnt;
vector<int> v[N];
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&tc);
	scanf("%d",&n);
	for(int i=1;i<n;i++) {
		int x,y;
		scanf("%d%d",&x,&y);
		v[x].emplace_back(x);
		v[y].emplace_back(y);
	}
	for(int i=1;i<=n;i++) {
		if(v[i].size()==n-1) rt=i;
		cnt+=(v[i].size()==1);
	}
	scanf("%d",&m);
	while(m--) {
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(n==2) rt=s;
		if(rt) {
			int ans=0;
			if(s==rt) {
				if(t==rt) ans+=(r>=n);
				else {
					if(ox==0&&oy==0) ++ans;
					else if(ox==0) ans+=(r>=n)+1;
					else if(oy==0) ans+=(r>=n)+1;
					else ans+=1+(r>=n)*2+(r>=n-1);
				}
			} else {
				if(t==s) ans+=(r>=n);
				else if(t==rt) {
					if(ox==0&&oy==0) ans+=(r>=n-1);
					else if(ox==0) ans+=(r>=n-1)+(r>=n);
					else if(oy==0) ans+=(r>=n-1)+(r>=n);
					else ans+=(r>=n-1)+2*(r>=n)+1;
				} else {
					if(ox==0&oy==0) ++ans;
					else if(ox==0) ans+=(r>=n-1)+(r>=n)+1;
					else if(oy==0) ans+=2+(r>=n);
					else ans+=1+(r>=n-1)+(r>=n)+1+(r>=n)+1+1+(r>=n-1)+(r>=n);
				}
			}
			printf("%d\n",ans);
		}
		else {
			if(r==1) {
				if(ox==1&&oy==1&&v[s].size()==1&&v[t].size()==1&&s!=t) printf("2\n");
				else if(v[t].size()==1&&s!=t) printf("1\n");
				else printf("0\n");
			} else if(r==2) {
				int ans=0;
				ans+=(ox==1&&oy==1&&v[s].size()==1&&v[t].size()==1&&s!=t);
				ans+=(v[t].size()==1&&s!=t);
				ans+=(cnt==2&&((n==2&&(s==t||oy==1))||(n>2&&v[s].size()==1&&v[t].size()==2&&((v[v[t][0]].size()==1&&v[t][0]!=s)||(v[v[t][1]].size()==1&&v[t][1]!=s)))));
				ans+=(cnt==2&&(ox==1&&oy==1&&n>2&&v[t].size()==1&&v[s].size()==2&&((v[v[s][0]].size()==1&&v[s][0]!=t)||(v[v[s][1]].size()==1&&v[s][1]!=t))));
				printf("%d\n",ans);
			}
		}
	}
	return 0;
}
//”Œº«£∫https://www.luogu.com.cn/article/1f0mcsi5
//Day1 8+0+12,how to be alive???(deleted) 
//start writing at 12:28,? pts
/*
0
10
4 1
2 4
6 4
4 7
3 4
10 4
4 9
4 8
5 4
100
1 2 1 1 1
*/
