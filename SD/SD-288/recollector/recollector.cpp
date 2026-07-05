#include<bits/stdc++.h>

using namespace std;

const long long mod = 998244353;
const int N = 5010;

int n;//n<=5000

int deep[N];//节点深度 
bool p[N][N];//树边是否存在 
int t[N];//节约算力，子节点数目 
int f[N];//父亲 
long long a,b;
int l[N][N];//深度可能性 
double q[N];//各点期望，方便子节点计算 
//不同深度下的期望 
double ans;//期望 

void check (int v)
//5000较小，考虑暴力,最坏：5000^2 
{
	int k=0;
	for (int i=1;i<=n;i++)
	{
		if (t[i]==k)
		{
			return ;
		}
		if (p[v][i]==1&&p[i][v]==1)
		{
			p[i][v]=0;
			t[i]--;
			f[i]=v;
			deep[i]=deep[v]+1;
			check(i);
			k++;
		}
	}
}

void js(int x)
{
	int k = 0;
	for (int i=1;i<=n;i++)
	{
		if (k==t[x])
		{
			break;
		}
		if (p[x][i])
		{
			js(i);
			k++;
		}
	}
	if (t[x]==0)
	{
		l[x][1]=1;
		l[f[x]][2]+=1;
		return ;
	}
	for (int i=1;i<=n;i++)
	{
		if (l[x][i])
		{
			l[f[x]][i+1]+=l[x][i];
		}
	}
	return ;
}

void dg(int x,int m,double num,int pq,int dp)
{
	if (dp == t[x])
	{
		q[pq]+=m/num;
//		cout<<pq<<" "<<m<<" "<<num<<" "<<m/num<<"\n";
		return ;
	}
	for (int i=1;i<=n;i++)
	{
		if (p[x][i]&&i!=pq)
		{
			for (int j=1;j<=n;j++)
			{
				if (l[i][j])
				{
//					cout<<i<<" "<<j<<" "<<l[i][j]<<"\n";
					dg(x,m,num+l[i][j],i,dp+1);
				}
			}
		}
	}
	return ;
}

void js_2(int x)
{
	if (t[x]==0)
	{
		return ;
	}
	for (int i=1;i<=n;i++)
	{
		if (p[x][i])
		{
			for (int j=1;j<=n;j++)
			{
				if (l[i][j])
				{
//					cout<<i<<" "<<j<<" "<<l[i][j]<<"\n";
					dg(x,l[i][j],l[i][j],i,1);//i点的期望 
				}
			}
			
		}
	}
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--)
	{ 
		//清空
		memset(deep,0,sizeof(deep));
		memset(t,0,sizeof(t));
		memset(f,0,sizeof(f));
		memset(p,0,sizeof(p));
		memset(l,0,sizeof(l));
		memset(q,0,sizeof(q));
		int u,v;
		cin>>n;
		deep[1]=1;
		//建树 
		for (int i=1;i<n;i++)
		{
			cin>>u>>v;
			if (deep[u]==deep[v]&&deep[u]==0)
			{
				p[u][v]=1;
				p[v][u]=1;
				t[u]++;
				t[v]++;
				//不确定谁是父节点，都储存
			}
			else if (deep[u]>0)
			//u is father
			{
				t[u]++;
//				cout<<u<<"\n";
				f[v]=u;
				deep[v]=deep[u]+1;
				p[u][v]=1;
				check(v);
				//v become others' father
			}
			else
			//v is father
			{
				t[v]++;
//				cout<<v<<"\n";
				f[u]=v;
				deep[u] = deep[v]+1;
				p[v][u]=1;
				check(u);
				//u become others' father
			}
		}
		/*
		for (int i=1;i<=n;i++)
		{
			for (int j=1;j<=n;j++)
			{
				if (p[i][j])
				{
					cout<<i<<"--"<<j<<"\n";
				}
			}
		}
		
		for (int i=1;i<=n;i++)
		{
			cout<<i<<" "<<t[i]<<"\n";
		}
		*/
		//特殊性质A 8pts
		int k=1;
		for (int i=1;i<=n;i++)
		{
			if (t[i]==1)
			{
				k++;
			}
		}
		if (k==n)
		{
			cout<<"0\n";
			continue;
		}
		//正式计算
		//考虑dfs 
		//计算方式过于暴力，考虑拿40分（与特殊性质A重和）
		//不会树上遍历咋办
		js(1);//求出可能深度
		//自上而下计算期望
		ans = 0; 
		q[1]=1;
		for (int i=1;i<=n;i++)
		{
			js_2(i);
		}
		for (int i=2;i<=n;i++)
		{
//			cout<<i<<" "<<q[i]<<"\n";
			q[i]=q[i]+((1-q[f[i]])*(q[i]));
			ans += q[i];
//			cout<<i<<" "<<q[i]<<"\n";
		}
//		cout<<ans<<"\n";
		//计算答案
		a=9;
		while(1)
		{
			if (int(ans*a)==ans*a)//处理不好整数判断啊 ，先这样有个输出吧 
			{
				b = ans*a;
				break;
			}
			a = a*10+9;
		}
		int m=0;
		while ((mod%a*m+b%a)%a!=0)
		{
			m++;
		}
		cout<<1ll*(mod*m+b)/a<<"\n";
	}
	/*
	分数求余：一个数乘分母取余模数等于分子
			  一个数乘分母后减去分子整除模数 
	*/
//	cout<<(1ll*665496238*3)%(mod)<<"\n";
//	cout<<((mod*2+8)/3)*3%(mod);
//	答案中不是九位数就是0，故推测枚举很快，选择枚举n
//	(mod%a*n)%a=a-b%a || (mod%a*n+b%a)%a==0
//	ans = (mod*n+b)/a
//  a/b-->期望 

	//小数化分数
	//尝试不断乘9,99,999,9999……找出循环节，进行计算
	//ans*999……为整数时停止，此时a=99……,b=ans*a 
	return 0;
}
