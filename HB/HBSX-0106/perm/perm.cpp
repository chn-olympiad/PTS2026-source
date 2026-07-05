#include "perm.h"
#include<string.h>
void init(int c, int t){
    return ;
}
std::vector<int> perm(int n){
    int a[15];
    a[1]=-1;
    a[2]=-1;
    a[3]=-1;
    a[4]=-1;
    a[5]=-1;
    a[6]=-1;
    a[7]=-1;
    a[8]=-1;
    a[9]=-1;
    a[10]=-1;
    bool f=true;
    int aa=query(0,0);
    if(aa!=0&&f==true){
        f=false;
        a[1]=0;
    }
    int ab=query(0,1);
    if(ab!=0&&f==true){
        f=false;
        a[2]=0;
    }
    int ac=query(0,2);
    if(ac!=0&&f==true){
        f=false;
        a[3]=0;
    }
    int ad=query(0,3);
    if(ad!=0&&f==true){
        f=false;
        a[4]=0;
    }
    int ae=query(0,4);
    if(ae!=0&&f==true){
        f=false;
        a[5]=0;
    }
    int af=query(0,5);
    if(af!=0&&f==true){
        f=false;
        a[6]=0;
    }
    int ag=query(0,6);
    if(ag!=0&&f==true){
        f=false;
        a[7]=0;
    }
    int ah=query(0,7);
    if(ah!=0&&f==true){
        f=false;
        a[8]=0;
    }
    int ai=query(0,8);
    if(ai!=0&&f==true){
        f=false;
        a[9]=0;
    }
    int aj=query(0,9);
    if(aj!=0&&f==true){
        f=false;
        a[10]=0;
    }
    int bb=query(1,1);
    int bc=query(1,2);
    int bd=query(1,3);
    int be=query(1,4);
    int bf=query(1,5);
    int bg=query(1,6);
    int bh=query(1,7);
    int bi=query(1,8);
    int bj=query(1,9);
    int cc=query(2,2);
    int cd=query(2,3);
    int ce=query(2,4);
    int cf=query(2,5);
    int cg=query(2,6);
    int ch=query(2,7);
    int ci=query(2,8);
    int cj=query(2,9);
    int dd=query(3,3);
    int de=query(3,4);
    int df=query(3,5);
    int dg=query(3,6);
    int dh=query(3,7);
    int di=query(3,8);
    int dj=query(3,9);
    int ee=query(4,4);
    int ef=query(4,5);
    int eg=query(4,6);
    int eh=query(4,7);
    int ei=query(4,8);
    int ej=query(4,9);
    int ff=query(5,5);
    int fg=query(5,6);
    int fh=query(5,7);
    int fi=query(5,8);
    int fj=query(5,9);
    int gg=query(6,6);
    int gh=query(6,7);
    int gi=query(6,8);
    int gj=query(6,9);
    int hh=query(7,7);
    int hi=query(7,8);
    int hj=query(7,9);
    int ii=query(8,8);
    int ij=query(8,9);
    int jj=query(9,9);
    a[1]=bj;
    if(cj!=bj){
        a[2]=cj;
        if(dj!=cj){
            a[3]=dj;
            if(ej!=dj){
                a[4]=ej;
                if(fj!=ej){
                    a[5]=fj;
                    if(gj!=fj){
                        a[6]=gj;
                        if(hj!=gj){
                            a[7]=hj;
                            if(ij!=hj){
                                a[8]=ij;
                                if(jj!=ij){
                                    a[9]=jj;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    a[10]=ai;
    if(ah!=ai){
        a[9]=ah;
        if(ag!=ah){
            a[8]=ag;
            if(af!=ag){
                a[7]=af;
                if(ae!=af){
                    a[6]=ae;
                    if(ad!=ae){
                        a[5]=ad;
                        if(ac!=ad){
                            a[4]=ac;
                            if(ab!=ac){
                                a[3]=ab;
                                if(aa!=ab){
                                    a[2]=aa;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    int num[15]={0},book[15]={0},ans;
    for(int i=0;i<=9;++i){
        if(a[1]!=-1){i=9;num[1]=a[1];}else num[1]=i;
        for(int j=0;j<=9;++j){
            if(a[2]!=-1){j=9;num[2]=a[2];}else num[2]=j;
            if(num[2]==num[1])continue;
            for(int k=0;k<=9;++k){
                if(a[3]!=-1){k=9;num[3]=a[3];}else num[3]=k;
                if(num[3]==num[2]||num[3]==num[1])continue;
                for(int l=0;l<=9;++l){
                    if(a[4]!=-1){l=9;num[4]=a[4];}else num[4]=l;
                    if(num[4]==num[1]||num[4]==num[2]||num[4]==num[3])continue;
                    for(int m=0;m<=9;++m){
                        if(a[5]!=-1){m=9;num[5]=a[5];}else num[5]=m;
                        if(num[5]==num[1]||num[5]==num[2]||num[5]==num[3]||num[5]==num[4])continue;
                        for(int o=0;o<=9;++o){
                            if(a[6]!=-1){o=9;num[6]=a[6];}else num[6]=o;
                            if(num[6]==num[1]||num[6]==num[2]||num[6]==num[3]||num[6]==num[4]||num[6]==num[5])continue;
                            for(int p=0;p<=9;++p){
                                if(a[7]!=-1){p=9;num[7]=a[7];}else num[7]=p;
                                if(num[7]==num[1]||num[7]==num[2]||num[7]==num[3]||num[7]==num[4]||num[7]==num[5]||num[7]==num[6])continue;
                                for(int q=0;q<=9;++q){
                                    if(a[8]!=-1){q=9;num[8]=a[8];}else num[8]=q;
                                    if(num[8]==num[1]||num[8]==num[2]||num[8]==num[3]||num[8]==num[4]||num[8]==num[5]||num[8]==num[6]||num[8]==num[7])continue;
                                    for(int r=0;r<=9;++r){
                                        if(a[9]!=-1){r=9;num[9]=a[9];}else num[9]=r;
                                        if(num[9]==num[1]||num[9]==num[2]||num[9]==num[3]||num[9]==num[4]||num[9]==num[5]||num[9]==num[6]||num[9]==num[7]||num[9]==num[8])continue;
                                        for(int s=0;s<=9;++s){
                                            if(a[10]!=-1){s=9;num[10]=a[10];}else num[10]=s;
                                            if(num[10]==num[1]||num[10]==num[2]||num[10]==num[3]||num[10]==num[4]||num[10]==num[5]||num[10]==num[6]||num[10]==num[7]||num[10]==num[8]||num[10]==num[9])continue;
                                            memset(book,0,sizeof(book));
                                            book[num[1]]=1;
                                            book[num[2]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ab)continue;
                                            book[num[3]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ac)continue;
                                            book[num[4]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ad)continue;
                                            book[num[5]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ae)continue;
                                            book[num[6]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=af)continue;
                                            book[num[7]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ag)continue;
                                            book[num[8]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ah)continue;
                                            book[num[9]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ai)continue;
                                            memset(book,0,sizeof(book));
                                            book[num[2]]=1;
                                            book[num[3]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=bc)continue;
                                            book[num[4]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=bd)continue;
                                            book[num[5]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=be)continue;
                                            book[num[6]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=bf)continue;
                                            book[num[7]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=bg)continue;
                                            book[num[8]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=bh)continue;
                                            book[num[9]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=bi)continue;
                                            book[num[10]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=bj)continue;
                                            memset(book,0,sizeof(book));
                                            book[num[3]]=1;
                                            book[num[4]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=cd)continue;
                                            book[num[5]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ce)continue;
                                            book[num[6]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=cf)continue;
                                            book[num[7]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=cg)continue;
                                            book[num[8]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ch)continue;
                                            book[num[9]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ci)continue;
                                            book[num[10]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=cj)continue;
                                            memset(book,0,sizeof(book));
                                            book[num[4]]=1;
                                            book[num[5]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=de)continue;
                                            book[num[6]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=df)continue;
                                            book[num[7]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=dg)continue;
                                            book[num[8]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=dh)continue;
                                            book[num[9]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=di)continue;
                                            book[num[10]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=dj)continue;
                                            memset(book,0,sizeof(book));
                                            book[num[5]]=1;
                                            book[num[6]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ef)continue;
                                            book[num[7]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=eg)continue;
                                            book[num[8]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=eh)continue;
                                            book[num[9]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ei)continue;
                                            book[num[10]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=ej)continue;
                                            memset(book,0,sizeof(book));
                                            book[num[6]]=1;
                                            book[num[7]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=fg)continue;
                                            book[num[8]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=fh)continue;
                                            book[num[9]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=fi)continue;
                                            book[num[10]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=fj)continue;
                                            memset(book,0,sizeof(book));
                                            book[num[7]]=1;
                                            book[num[8]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=gh)continue;
                                            book[num[9]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=gi)continue;
                                            book[num[10]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=gj)continue;
                                            memset(book,0,sizeof(book));
                                            book[num[8]]=1;
                                            book[num[9]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=hi)continue;
                                            book[num[10]]=1;
                                            for(int u=0;u<=9;++u){
                                                if(book[u]==0){
                                                    ans=u;
                                                    break;
                                                }
                                            }
                                            if(ans!=hj)continue;
                                            memset(book,0,sizeof(book));
                                            book[num[9]]=1;
                                            book[num[10]]=1;
                                            if(book[0]==0)ans=0;
                                            else if(book[1]==0)ans=1;
                                            else ans=2;
                                            if(ans!=ij)continue;
                                            return std::vector<int>{num[1],num[2],num[3],num[4],num[5],num[6],num[7],num[8],num[9],num[10]};
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return std::vector<int>{0};
}