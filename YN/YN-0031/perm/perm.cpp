#include<bits/stdc++.h>
#include "perm.h"
struct pointerm
{
    int loc;
    int num;
    int siz;
    bool dct;
};
bool cmp(pointerm x,pointerm y)
{
    return x.num<y.num;
}
void init(int c,int t)
{
    return;
}
std::vector<int> perm(int n)
{
	//std::cout<<"aaaaaaaaa";
    std::vector<int> a;
    bool u[n];
    pointerm b[n];
    int M=30001,m,k1=0,k2=0,p=0;
    for(int i=0;i<n;i++)
    {
        u[i]=true;
    }
    for(int i=0;M!=0;i++)
    {
        m=query(i+1,n-1);
        if(m<M)
        {
			M=m;if(m!=0){
            u[i]=false;
            b[k1].loc=i;
            b[k1].num=m;
            a[i]=m;
            if(k1!=0)
            {
                b[k1-1].siz=p;
                p=0;
            }
            b[k1].dct=true;
        }}
        else
        {
            p++;
        }
        if(m==0)
        {
            a[i]=0;
        } 
    }
    b[k1].siz=p-1;
    p=0;
    k2=k1+1;
    for(int i=n-1;M!=0;i--)
    {
        m=query(0,i);
        if(m<M)
        {
			M=m;
			if(m!=0){
            u[i]=false;
            b[k2].loc=i;
            b[k2].num=m;
            a[i]=m;
            if(k2!=k1+1)
            {
                b[k2-1].siz=p;
                p=0;
            }
            b[k2].dct=false;
        }}
        else
        {
            p++;
        } 
    }
    //std::cout<<"aaaaaaaaa";
    std::sort(b,b+k2,cmp);
    for(int i=0;i<k2;i++)
    {
        if(b[i].dct)
        {
            for(int j=1,k=1;j<=b[i].siz;k++)
            {
                if(u[b[i].num+k])
                {
                    a[b[i].loc+j]=b[i].num+k;
                    j++;
                }
            }
        }
        else
        {
            for(int j=1,k=1;j<=b[i].siz;k++)
            {
                if(u[b[i].num+k])
                {
                    a[b[i].loc-j]=b[i].num+k;
                    j++;
                }
            }
        }        
    }
    return a;
}
