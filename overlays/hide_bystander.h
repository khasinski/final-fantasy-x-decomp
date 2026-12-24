#ifndef FFX_HIDE_BYSTANDER_H
#define FFX_HIDE_BYSTANDER_H

/* Hides a character that is not a target of the Thor's Hammer scenes (09653, 09657); three models stay visible.
 * Include behind the type TargetGroup. */
static __inline__ void hide_bystander(TargetGroup *group, u8 *id)
{
    int i;

    for (i = 0; i < group->count; i++) {
        if (*id == group->targets[i].character.id) {
            return;
        }
    }
    switch (MsGetChrModelID(*id)) {
    case 0x106A:
    case 0x10F8:
    case 0x10FA:
        break;
    default:
        MsSetChrVisible(*id, 0);
        break;
    }
}

#endif
