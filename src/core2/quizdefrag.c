#include "core2/quizdefrag.h"
#include "su/quiz.h"

extern QuizState* D_80127614;

void func_8010E030(void)
{
    if (D_80127614 != NULL)
    {
        D_80127614 = defrag(D_80127614);
    }
}