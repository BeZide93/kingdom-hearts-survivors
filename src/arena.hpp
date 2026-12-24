#pragma once
#include "steam.hpp"
#include "run.hpp"
#include <array>
namespace kh {
inline Trap leave;
inline bool arenaProfile(){
    Ptr table=at<Ptr>(0x753490+8);
    if(table<base||table>base+0x2B0D720||!accessible(table+16*28,16)) return false;
    auto fn=read<Ptr>(table+16*28);
    if(fn<base+0x1000||fn>=base+0x579000||read<u32>(table+16*28+8)!=1) return false;
    leave=reinterpret_cast<Trap>(fn);
    return matches(0x3DF930,{0x48,0x89,0x5C,0x24,0x10,0x57,0x48,0x83,0xEC,0x40})
        && matches(0x3DFEB0,{0x40,0x53,0x48,0x83,0xEC,0x20,0x8B,0xC1,0x8B,0xD1})
        && matches(0x3E0460,{0x48,0x89,0x5C,0x24,0x10,0x48,0x89,0x74,0x24,0x18,0x57,0x48,0x83,0xEC,0x20})
        && matches(0x39D460,{0x40,0x56,0x48,0x83,0xEC,0x20,0x48,0x89,0x5C,0x24,0x30})
        && matches(0x3E6100,{0x48,0x83,0xEC,0x28,0xE8,0x57,0xA0,0xFF,0xFF,0xA9,0xF3,0xFF,0xFF,0xFF})
        && matches(0x3ABC80,{0x48,0x83,0xEC,0x28,0x8B,0x05,0x76,0x57,0x66,0x02});
}
struct Mob {
    Ptr p{},sheet{};
    u32 handle{},id{};
    int age{},missing{};
    bool boss{},credited{};
    float scale=1;
    bool same(const Actor& a) const {
        return a.ptr==p&&a.id==id&&a.handle==handle&&(!sheet||a.sheet==sheet);
    }
};
struct Arena {
    std::array<Mob,24> slots{};
    Pos anchor{};
    int requested{},wait{},failed{},throttle{};
    bool error=false;
    int count()const{
        int n=0;for(auto& x:slots) if(x.p) ++n;
        return n;
    }
    void spawn(Run& r,const Scene& s,int ceiling,int dt){
        if(error||r.phase==Phase::Offer||r.phase==Phase::Victory||r.spawnWait>0||
           count()>=r.cap(ceiling)||s.count>=ceiling) return;
        auto spec=r.pending();
        if(requested && requested!=spec.object){requested=0;wait=0;}
        auto row=reinterpret_cast<Ptr(*)(int)>(base+0x3DFEB0)(spec.object);
        const char* model=spec.object==302?"M_EX020":spec.object==301?"M_EX010":spec.object==303?"M_EX050":"M_EX420";
        if(!accessible(row,0x60)||read<int>(row)!=spec.object||
            std::memcmp(reinterpret_cast<void*>(row+8),model,8)){
            log("unexpected object row %d",spec.object);error=true;return;
        }
        const int sheets=at<int>(0x2A23950);
        auto used=at<float>(0x2A0F830),limit=at<float>(0x2A0F7DC);
        auto weight=read<Byte>(row+0x54);
        if(sheets<=20||sheets>80||!(used>=0&&limit>0&&limit<100000&&limit-used>=weight)||
           reinterpret_cast<bool(*)()>(base+0x3ABC80)()){
            if((throttle-=dt)<=0){log("spawn waiting free=%d cost=%.1f/%.1f weight=%d",sheets,used,limit,weight);throttle=5000;}
            return;
        }
        if(!reinterpret_cast<bool(*)(int,Ptr)>(base+0x3E6100)(spec.object,0)){
            if(!requested){
                requested=spec.object;wait=0;
                log("requesting files %d",requested);
                reinterpret_cast<void(*)(int,int,int)>(base+0x3E0460)(requested,-1,30);
                reinterpret_cast<void(*)(Ptr)>(base+0x39D460)(0);
            }
            if((wait+=dt)>10000){log("file timeout id=%d",requested);error=true;}
            return;
        }
        requested=wait=0;
        auto it=std::find_if(slots.begin(),slots.end(),[](auto& x){return !x.p;});
        if(it==slots.end()) return;
        const float angle=2.399963f*float(r.created%360);
        alignas(16) Pos p=anchor;
        p.x+=std::sin(angle)*320;p.z+=std::cos(angle)*320;
        auto obj=reinterpret_cast<Ptr(*)(int,const float*,float)>(base+0x3DF930)(spec.object,&p.x,angle+3.141593f);
        if(!obj){
            log("factory refused %d",spec.object);
            r.spawnWait=2500;
            if(++failed>=3) error=true;
            return;
        }
        if(!accessible(obj,0xA98)||decode(read<u32>(obj+4))!=obj){
            log("factory returned unexpected object");error=true;return;
        }
        failed=0;
        *it={obj,0,read<u32>(obj+4),u32(spec.object),0,0,spec.elite,false,spec.scale};
        r.accepted(spec.elite);
        log("spawn id=%d handle=%x free=%d cost=%.1f/%.1f",spec.object,it->handle,sheets,used,limit);
    }
    // Only credit a confirmed zero HP edge. Disappearing, transitioning or
    // recycling a handle must not create free levels or boss rewards.
    void update(Run& r,const Scene& s,int dt,Scene& targets){
        targets.player=s.player;
        for(auto& m:slots){
            if(!m.p) continue;
            m.age+=dt;
            const auto* a=s.find(m.handle);
            if(m.sheet&&!m.credited&&decode(m.handle)==m.p&&accessible(m.p,0xA98)&&
                read<u32>(m.p+4)==m.handle&&(!a||m.same(*a))&&
                read<Ptr>(m.p+0x5C0)==m.sheet&&sheetValid(m.sheet)&&read<int>(m.sheet)<=0){
                log("confirmed KO handle=%x elite=%d",m.handle,m.boss);
                m.credited=true;r.credit(m.boss);
            }
            if(!a||!m.same(*a)){
                m.missing+=dt;
                if((m.sheet&&m.missing>1000)||(m.age>5000&&!m.sheet)){
                    if(!m.sheet){log("unconfirmed spawn %x",m.handle);error=true;}
                    m={};
                }
                continue;
            }
            m.missing=0;
            if(a->hp<=0||m.credited) continue;
            if(!m.sheet){
                m.sheet=a->sheet;
                log("active id=%u hp=%d max=%d",a->id,a->hp,a->maxHP);
                if(m.scale>1&&a->hp==a->maxHP&&accessible(a->sheet,8,true)){
                    int hp=std::min(999999,int(float(a->hp)*m.scale));
                    auto value=reinterpret_cast<int*>(a->sheet);
                    value[1]=hp;value[0]=hp;
                }
            }
            targets.foes[targets.count++]=*a;
        }
    }
    void purge(const Scene& s){
        for(auto& m:slots){
            if(!m.p) continue;
            auto a=s.find(m.handle);
            if(a&&m.same(*a)&&current(*a)){
                Word arg=0x5244414000000000ULL|m.handle;
                leave(&arg);
            }
            m={};
        }
    }
};
}
