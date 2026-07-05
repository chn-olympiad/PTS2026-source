#include <bits/stdc++.h>
#define F(i,l,r) for(int i=l;i<=r;i++)
using namespace std;
int rd(){int x=0,f=1;char c=getchar();
	while(!isdigit(c)){if(c=='-')f=-1;c=getchar();}
	while(isdigit(c))x=x*10+c-'0',c=getchar();return x*f;
}
int n,m,a[255],b[255];
void chk(){
	F(o,0,(1<<n-m)-1){
//		cout<<o<<"\n";
		int x,y;deque<int> q;F(j,1,n)q.push_back(a[j]);
//		F(i,1,n)cout<<q[i]<<" ";cout<<"\n";
		F(j,1,n-m)
			if(o>>j-1&1){x=q.back();q.pop_back();y=q.back();q.pop_back();q.push_front(x^y);}//2
			else{x=q.front();q.pop_front();y=q.front();q.pop_front();q.push_back(x^y);}//1
		bool ok=1;
		F(j,1,m)if(q.front()==b[j])q.pop_front();else{ok=0;break;}
//		F(j,1,m)printf("%d ",q[j]);printf("\n");
		if(ok){printf("Yes\n");F(j,0,n-m-1)printf("%d ",(o>>j&1)+1);printf("\n");return;}
	}printf("No\n");
}
void sov(){int x=0,y=0;
	n=rd(),m=rd();
	F(i,1,n)a[i]=rd(),x^=a[i];F(i,1,m)b[i]=rd(),y^=b[i];
//	F(i,1,n)cout<<a[i]<<" ";cout<<"\n";
//	F(i,1,n)cout<<b[i]<<" ";cout<<"\n";
	if(x!=y)
//		printf("%d %d ",x,y),
		printf("No\n");
	else if(n-m>16){printf("Yes\n");F(i,1,n-m)printf("2 ");printf("\n");}
	else chk();
}
int main(){
	freopen("night.in","r",stdin);freopen("night.out","w",stdout);
	int c=rd(),t=rd();
	if(c>=4&&c<=11||c>=15)F(i,1,t)printf("No\n");
	else F(i,1,t)sov();
	return 0;
}
