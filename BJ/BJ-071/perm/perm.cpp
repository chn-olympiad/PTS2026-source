#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> v(n,-1);
    int l0=0,r0=n-1,mid;
    //int al[600600],ar[600600],aans[600600],tmp=0;
    int allst,arlst,aanslst;
    while(l0<r0)
    {
        mid=(l0+r0)>>1;

    //    cout<<l<<" "<<r<<" "<<mid<<endl;
    //    tmp++;
        //al[tmp]=l0,ar[tmp]=mid,aans[tmp]=query(l0,mid);
        allst=l0,arlst=mid,aanslst=query(l0,mid);
        if(aanslst>0)
        {
            r0=mid;
        }
        else
        {
            l0=mid+1;
        }
    }
    int l1=0,r1=n-1;
  //  tmp++;
    //al[tmp]=l0,ar[tmp]=r1,aans[tmp]=query(l0,r1);
    allst=l0,arlst=r1,aanslst=query(l0,r1);
    if(aanslst>1) l1=l0+1;
    else r1=l0-1;
    while(l1<r1)
    {
    //    cout<<l1<<" "<<r1<<endl;
        if(l1+r1<2*l0) mid=(l1+r1+1)>>1;
        else mid=(l1+r1)>>1;
    //    cout<<mid<<endl;
    //    tmp++;
        //al[tmp]=min(mid,l0),ar[tmp]=max(mid,l0),aans[tmp]=query(al[tmp],ar[tmp]);
        allst=std::min(mid,l0),arlst=std::max(mid,l0),aanslst=query(allst,arlst);
        if(aanslst>1)
        {
            if(mid<l0) l1=mid;
            else r1=mid;
        }
        else
        {
            if(mid<l0) r1=mid-1;
            else l1=mid+1;
        }
    }
    if(allst!=std::min(l0,l1)||arlst!=std::max(l0,l1))
    {
      //  tmp++;
        allst=std::min(l0,l1),arlst=std::max(l0,l1);
        aanslst=query(allst,arlst);
    }
//    cout<<tmp<<" "<<l0<<" "<<l1<<endl;
    v[l0]=0,v[l1]=1;
    int nxt=2;//下一个要找的
    while(nxt<n)
    {
        for(int i=nxt;i<=aanslst-1;i++)
        {
            for(int j=allst+1;j<arlst;j++)
            {
                if(v[j]==-1)
                {
                    v[j]=nxt;
                    /*
                    cout<<"*"<<j<<":"<<nxt<<endl;
                    if(a[j]==nxt) cout<<"yes"<<endl;//*/
                    break;
                }
            }
            nxt++;
        }
        if(nxt==n)
        {
        //    cout<<tmp<<endl;
            return v;
        }
        int ln=0,rn=n-1,ql=allst,qr=arlst;
    //    cout<<ql<<" "<<qr<<endl;
    //    tmp++;
        allst=ql,arlst=rn,aanslst=query(allst,arlst);
        if(aanslst>nxt) ln=qr+1;
        else rn=ql-1;
   //     cout<<"start"<<nxt<<":"<<ln<<" "<<rn<<endl;
        while(ln<rn)
        {
            if(ln+rn<2*ql) mid=(ln+rn+1)>>1;
            else mid=(ln+rn)>>1;
       //     tmp++;
            allst=std::min(mid,ql),arlst=std::max(mid,qr),aanslst=query(allst,arlst);
   //         cout<<al[tmp]<<" "<<ar[tmp]<<" "<<aans[tmp]<<endl;
            if(aanslst>nxt)
            {
                if(mid>qr) rn=mid;
                else ln=mid;
            }
            else
            {
                if(mid>qr) ln=mid+1;
                else rn=mid-1;
            }
   //         cout<<ln<<" "<<rn<<endl;
        }
        v[ln]=nxt;
        /*
        cout<<"*"<<ln<<":"<<nxt<<endl;
        if(a[ln]==nxt) cout<<"yes"<<endl;//*/
        nxt++;
        if(allst!=std::min(ql,ln)||arlst!=std::max(qr,ln))
        {
        //    tmp++;
            allst=std::min(ql,ln),arlst=std::max(qr,ln);
            aanslst=query(allst,arlst);
        }
    }
//    cout<<tmp<<endl;
    return v;
}



