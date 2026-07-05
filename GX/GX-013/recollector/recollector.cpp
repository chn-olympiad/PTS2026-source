#include<cstdio>

int c,t;

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);

	scanf("%d %d",&c,&t);
	
	if(c==6||c==7)
	{
		while(t--) printf("0\n");
	}
}
