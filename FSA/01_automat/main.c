#include <string.h>
#include "fsm.h"
#include "test.h"

static void rq_eq(const char *in, const char *expected, int line) {
  char out[256];
  size_t n = Remove_Quoted(in, out);
  if (strcmp(out, expected) == 0 && n == strlen(expected)) { test_pass++; return; }
  test_fail++;
  printf("  FAIL main.c:%d: vstup [%s] ocekavano [%s] dostal [%s] (n=%zu)\n",
         line, in, expected, out, n);
}
#define RQ(in, exp) rq_eq(in, exp, __LINE__)

int main(void) {
  TEST_SECTION("Uloha 1: Is_Decimal");
  const char *ok[]  = {"0", "42", "-7", "3.14", "-0.5", "007", "10.250"};
  const char *bad[] = {"", "-", ".5", "5.", "1.2.3", "12a", "+3", " 1",
                       "1 ", "--1", "-.5", "1-", "a"};
  for (size_t i = 0; i < sizeof ok / sizeof *ok; i++) {
    if (Is_Decimal(ok[i])) test_pass++;
    else { test_fail++; printf("  FAIL: \"%s\" melo byt PRIJATO\n", ok[i]); }
  }
  for (size_t i = 0; i < sizeof bad / sizeof *bad; i++) {
    if (!Is_Decimal(bad[i])) test_pass++;
    else { test_fail++; printf("  FAIL: \"%s\" melo byt ODMITNUTO\n", bad[i]); }
  }
  CHECK(!Is_Decimal(NULL));

  TEST_SECTION("Uloha 2: Remove_Quoted");
  RQ("bez uvozovek", "bez uvozovek");
  RQ("ahoj \"svete\" jak", "ahoj  jak");
  RQ("a\"b\"c\"d\"e", "ace");
  RQ("\"vse\"", "");
  RQ("a\"\"b", "ab");
  RQ("a\"neukonceno", "a");
  RQ("", "");
  CHECK(Remove_Quoted(NULL, NULL) == 0);

  return TEST_SUMMARY();
}
