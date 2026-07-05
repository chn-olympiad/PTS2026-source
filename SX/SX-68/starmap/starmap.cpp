//放两道交互也是没谁了
//T2不是标的传统题吗，咋是交互
//乐了，D1+D2严格等于0PTS
//反正才高一，摆了就摆了吧
//还是技不如人，明年再战：)
//许愿明年能进队QAQ
//如果有做迷惑行为大赏的，
//我和昨天那个忘记求怎么逆元的是同一个人
//昨天那个做法假了，但是假的不多
//本来想在这里把修正方法写上的，但我累了
//随便打个扫描线板子就撤吧
//回去还可以把代码下下来在洛谷上交一发 )
//最后：洛谷关注lk_er喵
//(吸引注意)
//feropen(";//feropen(";
//feropen(";//feropen(";
//feropen(";//feropen(";
//feropen(";//feropen(";
//feropen(";//feropen(";
//feropen(";//feropen(";
//feropen(";//feropen(";
//feropen(";//feropen(";
//feropen(";//feropen(";
//我去我完了，怎么扫描线没写出来
//马上交卷了，没时间了
//我还是原地退役算了 :(
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+5;
int x[N],y[N];
struct lne
{
	int x,dw,up,val;
}sgment[N];
bool cmp(lne x,lne y)
{
	return x.x<y.x;
}
int pos[N];
struct info
{
	int l,r,mn,add,len;
}tr[N*4];
void pushup(int u)
{
	if(tr[u*2].mn<tr[u*2+1].mn)
	{
		tr[u].mn=tr[u*2].mn;
		tr[u].len=tr[u*2].len;
	}
	if(tr[u*2].mn>tr[u*2+1].mn)
	{
		tr[u].mn=tr[u*2+1].mn;
		tr[u].len=tr[u*2+1].len;
	}
	if(tr[u*2].mn==tr[u*2+1].mn)
	{
		tr[u].mn=tr[u*2].mn;
		tr[u].len=tr[u*2].len+tr[u*2+1].len;
	}
}
void pushdown(int u)
{
	tr[u*2].add+=tr[u].add;
	tr[u*2+1].add+=tr[u].add;
	tr[u*2].mn+=tr[u].add;
	tr[u*2+1].mn+=tr[u].add;
	tr[u].add=0;
}
void bui(int u,int l,int r)
{
	tr[u].l=l,tr[u].r=r;
	if(l==r)
	{
		tr[u].mn=0;
		tr[u].len=y[l]-y[l-1];
		return ;
	}
	int mid=(tr[u].l+tr[u].r)/2;
	bui(u*2,l,mid);
	bui(u*2+1,mid+1,r);
	pushup(u);
}
void change(int u,int l,int r,int v)
{
	if(tr[u].l>=l&&tr[u].r<=r)
	{
		tr[u].add+=v;
		tr[u].mn+=v;
		return ;
	}
	pushdown(u);
	int mid=(tr[u].l+tr[u].r)/2;
	if(l<=mid) change(u*2,l,r,v);
	if(r>mid) change(u*2+1,l,r,v);
	pushup(u);
}
int query(int u,int l,int r)
{
	if(tr[u].l>=l&&tr[u].r<=r)
	{
		if(!tr[u].mn) return tr[u].len;
		else return 0;
	}
	pushdown(u);
	int mid=(tr[u].l+tr[u].r)/2,sum=0;
	if(l<=mid) sum+=query(u*2,l,r);
	if(r>mid) sum+=query(u*2+1,l,r);
	return sum;
}
signed main()
{
	int n;
	cin>>n;
	int cnt1=0,cnt2=0,cnt3=0;
	int hst=0;
	for(int i=1;i<=n;i++)
	{
		int dx,dy,ux,uy;
		cin>>dx>>dy>>ux>>uy;
		hst=max({hst,dy,uy});
		x[++cnt1]=dx;
		x[++cnt1]=ux;
		y[++cnt3]=dy;
		y[++cnt3]=uy;
		sgment[++cnt2]={dx,dy,uy,1};
		sgment[++cnt2]={ux,dy,uy,-1};
	}
	sort(x+1,x+cnt1+1);
	unique(x+1,x+cnt1+1);
	sort(y+1,y+cnt3+1);
	int k=unique(y+1,y+cnt3+1)-y;
	k--;
	bui(1,1,k);
	for(int i=1;i<=k;i++)
		pos[y[i]]=i;
	sort(sgment+1,sgment+cnt2+1,cmp);
	int ans=0;
	int id=1;
	for(int i=1;i<=cnt1;i++)
	{
		int wdth=x[i]-x[i-1];
		int len=hst-query(1,1,k);

//		cout<<wdth<<" "<<len<<endl;

		ans+=(wdth*len);
		while(sgment[id].x==x[i])
		{
			change(1,pos[sgment[id].dw],pos[sgment[id].up],sgment[id].val);
			id++;
		}
	}
	cout<<ans;
	return 0;
}