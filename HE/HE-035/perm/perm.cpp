#include "perm.h"

int query (int l, int r) {
    return grader::query(l, r);
}
struct jade
{
    int l,r;
}qj[30010];
void init(int c, int t) {
    return;
}
int gdl(int ld,int zr,int val)
{

    int l=ld+1,r=zr,pos;
    //std::cout<<l<<" "<<r<<" "<<val<<"!!!!!!"<<std::endl;
    while(1)
    {
        int mid=(l+r)>>1;
        int x=query(ld,mid);
        pos=mid;
        //std::cout<<ld<<" "<<mid<<" "<<x<<" "<<l<<" "<<r<<std::endl;
        if(x>val)
        {
            r=mid;
        }
        else
        {
            l=mid+1;
        }
        if(l+2>=r)
        {
            if(query(ld,pos)>val&&query(ld,pos-1)==val&&l+2>=r)
            {
                return pos;
            }
        }

    }
    return pos;
}
int gdr(int zl,int rd,int val)
{

    int l=zl,r=rd-1,pos;
    //std::cout<<l<<" "<<r<<" "<<val<<"!!!!!!"<<std::endl;
    while(1)
    {
        int mid=(l+r+1)>>1;
        int x=query(mid,rd);
        pos=mid;
        //std::cout<<rd<<" "<<mid<<" "<<x<<" "<<l<<" "<<r<<std::endl;
        if(x>val)
        {
            l=mid;
        }
        else
        {
            r=mid-1;
        }
        if(l+2>=r)
        {
            if(query(pos,rd)>val&&query(pos+1,rd)==val&&l+2>=r)
            {
                return pos;
            }
        }

    }
    return pos;
}
std::vector<int> perm(int n) {
	memset(qj,0,sizeof(qj)); 
    std::vector <int> v;
    int cz[n+5];
    for(int i=0;i<n;i++)
    {
        v.push_back(-1);
        cz[i]=-1;
    }
    int x=query(0,n-2);
    v[n-1]=x;
    cz[x]=n-1;
    int y=query(1,n-1);
    v[0]=y;
    cz[y]=0;
    if(x!=0&&y!=0)
    {
        int pos=gdl(0,n-2,0);
        v[pos]=0;
        cz[0]=pos;
    }
    if(x!=1&&y!=1)
    {
        int ls=query(cz[0],n-1);
        int pos;
        if(ls>1)
        {
            pos=gdl(cz[0],n-2,1);
        }
        else
        {
            pos=gdr(0,cz[0],1);
        }
        v[pos]=1;
        cz[1]=pos;
    }
    int ld=std::min(cz[0],cz[1]);
    int rd=std::max(cz[0],cz[1]);
    for(int i=2;i<=std::max(x-1,y-1);i++)
    {
        if(i==x||i==y)
        {
            continue;
        }
        if(i>std::min(x,y))
        {
            if(std::min(x,y)==x)
            {
                rd=n-1;
            }
            else
            {
                ld=0;
            }
        }
        int ls=query(ld,rd);
        if(ls>i)
        {
            qj[i]={ld+1,rd-1};
            continue;
        }
        //std::cout<<i<<" "<<ld<<" "<<rd<<"1313231"<<std::endl;
        int pos=0;
        ls=query(0,rd);
        if(ls>i)
        {
            pos=gdr(0,rd,i);
        }
        else
        {
            pos=gdl(ld,n-1,i);
        }
        v[pos]=i;
        cz[i]=pos;
        ld=std::min(ld,pos);
        rd=std::max(rd,pos);
    }
    for(int i=std::max(x+1,y+1);i<=n-1;i++)
    {
        qj[i].l=1;
        qj[i].r=n-2;
    }
    std::vector <int> sy;
    for(int i=0;i<n;i++)
    {
       if(cz[i]==-1)
       {
           for(int j=qj[i].l;j<=qj[i].r;j++)
           {
               if(v[j]==-1)
               {
                   v[j]=i;
                   break;
               }
           }
       }
    }
    int js=0;
    for(int i=0;i<n;i++)
    {
        if(v[i]==-1)
        {
            v[i]=sy[js];
            js++;
        }
    }
    return v;
}
