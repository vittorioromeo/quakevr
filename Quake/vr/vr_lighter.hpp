#pragma once
namespace qvr::hands {struct State;}
namespace qvr::lighter {
bool held(int hand);
int heldHand();
bool enabled();
int frame();
bool lit();
void update(const hands::State& s);
void init();
void reset();
bool button(int hand,bool grip,bool pressed);
}
