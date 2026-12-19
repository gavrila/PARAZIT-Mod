#ifndef GAME_PARAZIT_REVIEW_H
#define GAME_PARAZIT_REVIEW_H

#include "parazit_review_rules.h"

struct gentity_s;
namespace parazit {

void ReviewSync();
void ReviewResetSlot(int slot);
ReviewShot ReviewBeginShot(const gentity_s* shooter);
void ReviewObserveHit(ReviewShot* shot, const gentity_s* shooter,
                      const gentity_s* target, int mod, bool head);
void ReviewEndShot(const gentity_s* shooter, const ReviewShot& shot);

} // namespace parazit
#endif
