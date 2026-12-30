// The few C++ runtime functions the driver needs, so that it depends on nothing but HarmonyOS' C library.
#include <string>
#include <mutex>
#include <unordered_map>
#include <memory>
#include <new>
#include <cstdlib>
#include <cmath>
void*operator new(size_t n){ void*p=malloc(n?n:1); if(!p)abort(); return p; } void*operator new[](size_t n){ return operator new(n); }
void operator delete(void*p)noexcept{ free(p); } void operator delete(void*p,size_t)noexcept{ free(p); } void operator delete[](void*p)noexcept{ free(p); } void operator delete[](void*p,size_t)noexcept{ free(p); }
namespace std {
  void __throw_system_error(int){ abort(); } void __throw_length_error(const char*){ abort(); } void __throw_bad_array_new_length(){ abort(); } void __throw_bad_alloc(){ abort(); } void __throw_logic_error(const char*){ abort(); } void __throw_out_of_range_fmt(const char*,...){ abort(); } void __throw_out_of_range(const char*){ abort(); }
  __thread void*__once_callable; __thread void(*__once_call)();
  bool _Sp_make_shared_tag::_S_eq(const type_info&)noexcept{ return false; }
  namespace __detail {
    size_t _Prime_rehash_policy::_M_next_bkt(size_t n)const{ if(n<13)n=13; for(n|=1;;n+=2){ bool p=true; for(size_t d=3;d*d<=n;d+=2)if(n%d==0){ p=false; break; } if(p)break; } _M_next_resize=(size_t)floor((double)n*_M_max_load_factor); return n; }
    pair<bool,size_t> _Prime_rehash_policy::_M_need_rehash(size_t bkt,size_t elt,size_t ins)const{ if(elt+ins<=_M_next_resize)return {false,0}; size_t want=(size_t)floor((double)max(elt+ins,_M_next_resize?0ul:11ul)/_M_max_load_factor)+1; if(want>bkt)return {true,_M_next_bkt(max(want,bkt*2))}; _M_next_resize=(size_t)floor((double)bkt*_M_max_load_factor); return {false,0}; }
  }
  template class basic_string<char>;
}
extern "C" { void __once_proxy(){ std::__once_call(); } int __gxx_personality_v0(...){ abort(); }
void*gzopen(const char*,const char*){ return nullptr; } int gzwrite(void*,const void*,unsigned){ return 0; } int gzflush(void*,int){ return 0; } int gzclose(void*){ return 0; } const char*gzerror(void*,int*e){ if(e)*e=0; return ""; } }

// Also needed by ACO, the shader compiler of RADV (Xclipse).
#include <map>
#include <new>
#include <cstdlib>
namespace std {
typedef _Rb_tree_node_base N;
static void turn(N*x,N*&root,bool left){
  N*y=left?x->_M_right:x->_M_left; N*m=left?y->_M_left:y->_M_right;
  (left?x->_M_right:x->_M_left)=m; if(m)m->_M_parent=x; y->_M_parent=x->_M_parent;
  if(x==root)root=y; else if(x==x->_M_parent->_M_left)x->_M_parent->_M_left=y; else x->_M_parent->_M_right=y;
  (left?y->_M_left:y->_M_right)=x; x->_M_parent=y;
}
static bool black(N*n){ return !n||n->_M_color==_S_black; }
N*_Rb_tree_increment(N*x)throw(){
  if(x->_M_right){ x=x->_M_right; while(x->_M_left)x=x->_M_left; return x; }
  N*p=x->_M_parent; while(x==p->_M_right){ x=p; p=p->_M_parent; } return x->_M_right!=p?p:x;
}
N*_Rb_tree_decrement(N*x)throw(){
  if(x->_M_color==_S_red&&x->_M_parent->_M_parent==x)return x->_M_right;
  if(x->_M_left){ x=x->_M_left; while(x->_M_right)x=x->_M_right; return x; }
  N*p=x->_M_parent; while(x==p->_M_left){ x=p; p=p->_M_parent; } return p;
}
void _Rb_tree_insert_and_rebalance(const bool left,N*x,N*p,N&h)throw(){
  N*&root=h._M_parent; x->_M_parent=p; x->_M_left=x->_M_right=0; x->_M_color=_S_red;
  if(left){ p->_M_left=x; if(p==&h){ h._M_parent=x; h._M_right=x; } else if(p==h._M_left)h._M_left=x; }
  else { p->_M_right=x; if(p==h._M_right)h._M_right=x; }
  while(x!=root&&x->_M_parent->_M_color==_S_red){
    N*q=x->_M_parent,*g=q->_M_parent; bool l=q==g->_M_left; N*u=l?g->_M_right:g->_M_left;
    if(!black(u)){ q->_M_color=u->_M_color=_S_black; g->_M_color=_S_red; x=g; continue; }
    if(x==(l?q->_M_right:q->_M_left)){ x=q; turn(x,root,l); q=x->_M_parent; }
    q->_M_color=_S_black; g->_M_color=_S_red; turn(g,root,!l);
  }
  root->_M_color=_S_black;
}
N*_Rb_tree_rebalance_for_erase(N*const z,N&h)throw(){
  N*&root=h._M_parent; N*y=z,*x,*xp;
  if(y->_M_left&&y->_M_right){ y=y->_M_right; while(y->_M_left)y=y->_M_left; }
  x=y->_M_left?y->_M_left:y->_M_right;
  if(z==h._M_left)h._M_left=z->_M_right?_Rb_tree_increment(z):z->_M_parent;
  if(z==h._M_right)h._M_right=z->_M_left?_Rb_tree_decrement(z):z->_M_parent;
  auto put=[&](N*n){ if(root==z)root=n; else if(z->_M_parent->_M_left==z)z->_M_parent->_M_left=n; else z->_M_parent->_M_right=n; };
  _Rb_tree_color gone;
  if(y!=z){
    z->_M_left->_M_parent=y; y->_M_left=z->_M_left;
    if(y!=z->_M_right){ xp=y->_M_parent; if(x)x->_M_parent=xp; xp->_M_left=x; y->_M_right=z->_M_right; z->_M_right->_M_parent=y; } else xp=y;
    put(y); y->_M_parent=z->_M_parent; gone=y->_M_color; y->_M_color=z->_M_color;
  } else { xp=z->_M_parent; if(x)x->_M_parent=xp; put(x); gone=z->_M_color; }
  if(gone==_S_black){
    while(x!=root&&black(x)){
      bool l=x==xp->_M_left; N*w=l?xp->_M_right:xp->_M_left;
      if(!black(w)){ w->_M_color=_S_black; xp->_M_color=_S_red; turn(xp,root,l); w=l?xp->_M_right:xp->_M_left; }
      if(black(w->_M_left)&&black(w->_M_right)){ w->_M_color=_S_red; x=xp; xp=x->_M_parent; continue; }
      if(black(l?w->_M_right:w->_M_left)){ (l?w->_M_left:w->_M_right)->_M_color=_S_black; w->_M_color=_S_red; turn(w,root,!l); w=l?xp->_M_right:xp->_M_left; }
      w->_M_color=xp->_M_color; xp->_M_color=_S_black; (l?w->_M_right:w->_M_left)->_M_color=_S_black; turn(xp,root,l); break;
    }
    if(x)x->_M_color=_S_black;
  }
  return z;
}
void __throw_invalid_argument(const char*){ abort(); }
}
void*operator new(size_t n,const std::nothrow_t&)noexcept{ return malloc(n?n:1); }
extern "C" void __cxa_pure_virtual(){ abort(); }
