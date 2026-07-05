#include<bits/stdc++.h>
using namespace std;
char s[210],t[20];
int f[2010][2],fth[2010][2],gth[2010][2];
inline int calc(int n,int x)
{
	if(x<n) return x*(x+1)/2;
	return (x-n+1)*(n-1)+n*(n-1)/2;
}
void prt(int i,int fl,int ff)
{
	int j;
	if(!i) return;
	prt(fth[i][fl],gth[i][fl],1);
	for(j=fth[i][fl]+1;j<=i;++j) putchar('0');
	if(ff) putchar('1');
	return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int i,j,mask,lenn,cases,tt,n,m,num,fl;
	scanf("%d%d",&cases,&tt);
	while(tt--)
	{
		scanf("%d%d%s",&n,&m,s);
		if(cases<=3)
		{
			s[n]=127;
			for(lenn=n;lenn<=15;++lenn)
			{
				for(mask=0;mask<=(1<<lenn)-1;++mask)
				{
					for(i=0;i<=lenn-1;++i)
						t[i]=(mask>>i&1)+'0';
					num=fl=0;
					for(i=0;i<=lenn-1;++i)
					{
						for(j=i;j<=lenn-1;++j)
							if(s[j-i]!=t[j]) break;
						if(j==lenn)
						{
							if(s[j-i]==127) {fl=1;num+=j-i-1;}
							else num+=j-i;
						}
						else
						{
							if(s[j-i]==127) {fl=1;num+=j-i-1;}
							else if(s[j-i]<t[j]) num+=j-i;
							else num+=lenn-i;
						}
					}
					if(num==m&&fl) break;
				}
				if(mask<=(1<<lenn)-1)
				{
					for(i=0;i<=lenn-1;++i) putchar(t[i]);
					putchar('\n');
					break;
				}
			}
			if(lenn>15) puts("Impossible");
		}
		else if(cases<=6)
		{
			f[0][0]=0;f[0][1]=1e9;
			for(i=1;i<=m;++i)
			{
				f[i][0]=f[i][1]=1e9;
				for(j=1;calc(n,j)<=i&&j<n;++j)
				{
					fl=calc(n,j);
					if(f[i-fl][0]+j+1<f[i][0])
					{
						f[i][0]=f[i-fl][0]+j+1;
						fth[i][0]=i-fl;
						gth[i][0]=0;
					}
				}
				for(j=n;calc(n,j)<=i;++j)
				{
					fl=calc(n,j);
					if(f[i-fl][0]+j+1<f[i][1])
					{
						f[i][1]=f[i-fl][0]+j+1;
						fth[i][1]=i-fl;
						gth[i][1]=0;
					}
					if(f[i-fl][1]+j+1<f[i][1])
					{
						f[i][1]=f[i-fl][1]+j+1;
						fth[i][1]=i-fl;
						gth[i][1]=1;
					}
				}
			}
			if(f[m][1]>9e8) puts("Impossible");
			else {prt(m,1,0);putchar('\n');}
		}
	}
	return 0;
}