// Structs defined inside a function body, read by a CN statement and by a loop invariant

struct point {
  int x;
  int y;
};

int statement(void)
{
  struct pair { int a; int b; } p;
  p.a = 1;
  p.b = 2;
  /*@ assert(p.a == 1); @*/
  return p.a + p.b;
}

int loop_invariant(void)
{
  struct seg { struct point start; struct { int c; } named; } s;
  s.start.x = 0;
  s.start.y = 1;
  s.named.c = 7;
  while (s.start.x < 3)
  /*@ inv s.named.c == 7; s.start.y == 1; 0 <= s.start.x; s.start.x <= 3; @*/
  {
    s.start.x = s.start.x + 1;
  }
  /*@ assert(s.start.x == 3); @*/
  return s.start.x + s.named.c;
}

int untagged(void)
{
  typedef struct { int v; } boxed;
  boxed b;
  b.v = 4;
  /*@ assert(b.v == 4); @*/
  return b.v;
}

int main(void)
{
  int r = statement() + loop_invariant() + untagged();
  return r - 17;
}
