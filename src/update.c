#include "common.h"
#include "camera.h"
#include "draw.h"
#include "update.h"
#include "spu.h"
#include "init.h"
#include "cheat.h"

void func_800175A4(void);
void func_80019928(int index);
void func_8001A6F8(void);
void func_8001B050(enum UpdateFlags);

// https://decomp.me/scratch/LFYzv
//INCLUDE_ASM("asm/nonmatchings/update", func_800159C8);
void func_800159C8(void) {
    int *inputStatePtr = &D_800683A4;
    int isDemoMode;
    int *timeLimitPtr;

    if ((*inputStatePtr & 0x100) != 0) {
        D_8006768C = 0x5A;
    }

    D_80067008++;

    func_8001B050(0x7B);

    if ((*inputStatePtr & 0x800) != 0 ||
        g_Pad.controllerType < 2) {
        if (D_80067100 == 0 &&
            D_8006701C == 0 &&
            D_80066F68 == 0 &&
            g_Spyro.m_Timer >= 0 &&
            D_800681C8 == 0) {
            func_800175A4();
        }
    }

    if (D_80067100 != 0) {
        func_800539A8();
    }

    isDemoMode = D_80067024;

    if (isDemoMode != 1) {
        return;
    }

    timeLimitPtr = D_80066F28;

    if (D_80067008 >= *timeLimitPtr - 0x12) {
        if (D_80066F68 == 0) {
            D_80066F68 = 0x10;
        }

        if (D_80067008 >= *timeLimitPtr - 0x12) {
            if (D_80066F68 != 0) {
                D_80066F68 += 0x10;

                if (D_80066F68 >= 0x100) {
                    D_80067178 = isDemoMode;
                }
            }
        }
    }

    if (D_80067178 != 0) {
        if (D_80066F68 < 0x100) {
            func_8004D810();
        }

        func_8004C484();
        func_80019230(0x11);

        g_DrawUpdateState.field_10 = 0;
        D_80066EEC = 0;
        D_800698BB = D_800670E4;
    }
}

// https://decomp.me/scratch/9wXTs
//INCLUDE_ASM("asm/nonmatchings/update", func_80015BE4);
void func_80015BE4(
    Moby *moby,
    int arg1,
    int arg2
) {
    unsigned char *resourceData;
    unsigned char *textCursor;
    unsigned char *wordStart;
    unsigned char *soundRecord;
    unsigned char *soundData;

    TextResourceHeader *resourceHeader;

    char formattedText[8];

    int savedValue;
    int soundIndex;
    int markerIndex;

    int characterCode;
    int glyphWidth;
    int horizontalOffset;
    int verticalOffset;
    int lineIndex;
    int formatIndex;
    int formattedCharIndex;

    short linkIndex;
    short soundValue;

    resourceData = moby->mobyTag;

    D_800670DC = arg1;
    D_80067120 = arg2;

    resourceData[7] = 0;

    if (D_800681C8 != 1) {
        D_80067134 = 0;
    } else {
        D_80067134 = D_800681C8;
    }

    savedValue = D_80067144;

    D_800681C8 = 1;
    D_8006704C = 1;
    D_80067130 = 0;
    D_80066F78 = moby;
    D_8006706C = 0;
    D_80066EF0 = 0;
    D_80066EF4 = 0;
    D_80067094 = 0;
    D_80066F7C = 0;
    D_80066FE4 = 0;
    D_800670B8 = 0;
    D_8006714C = 0;
    D_80066F10 = 0;
    D_80066F48 = 0;
    D_8006713C = 0;
    D_80066F08 = 0;
    D_80066FCC = 0;
    D_80067164 = 0;
    D_80066FE8 = -1;
    D_80066F94 = 0;
    D_80067104 = 0;
    D_80067138 = savedValue;

    func_800539A8();
    func_8003A0D8(moby);

    /* Select the active entry from the text resource. */
    resourceHeader = (TextResourceHeader *)resourceData;
    resourceHeader->field_04 = resourceHeader->field_02;
    resourceData = resourceHeader->entryPointers[resourceHeader->field_02];

    /* Check for an optional sound record associated with this entry. */
    D_8006703C = 0xFF;

    if (resourceData[1] == 0x28) {
        soundIndex = resourceData[2] - 1;

        D_8006703C = soundIndex;

        if (D_80067144 != 0) {
            soundRecord = (unsigned char *)(
                (soundIndex * 8) + (unsigned int)D_80066F20
            );

            soundData = (unsigned char *)D_80066D44 +
                *(int *)(soundRecord + 4);

            func_80012C58(
                soundData,
                soundData + *(short *)(soundRecord + 2),
                *(short *)soundRecord
            );
        } else {
            D_8006703C = 0xFF;
        }
    }

    if (D_8006703C == 0xFF) {
        D_80067138 = 0;
    }

    horizontalOffset = 0;
    verticalOffset = 0;

    /* Skip the entry header to reach the text bytes. */
    resourceData += resourceData[0];
    textCursor = resourceData;
    wordStart = resourceData;

    D_8006A8CC[0] = resourceData;

    /*
     * Parse text, control characters, links and formatting markers.
     *
     * 0xFF terminates the text.
     * 0x20 represents a space.
     * 0x40 consumes an additional byte.
     * 0x26 introduces a link.
     * 0x5C introduces a line break.
     * 0x5E introduces a formatting marker.
     */
    if (*textCursor != 0) {
        while (*textCursor != 0) {
            characterCode = *textCursor;

            if (characterCode == 0xFF) {
                break;
            }

            if (characterCode == 0x20) {
                horizontalOffset += 0xB;
                verticalOffset = 0;
                wordStart = textCursor + 1;

            } else if (characterCode == 0x40) {
                textCursor++;

            } else {
                /*
                 * Links and explicit line breaks share line-start
                 * handling. Links additionally register their pointer.
                 */
                if (characterCode == 0x26 || characterCode == 0x5C) {
                    if (characterCode == 0x26) {
                        linkIndex = D_80066F10;
                        D_80066F10 = linkIndex + 1;

                        D_8006A8B4[linkIndex] = textCursor + 1;

                        if (textCursor[1] == 0x5B) {
                            D_80066F08 = 1;

                            /*
                             * Preserve the repeated pointer-table write
                             * for the bracketed link form.
                             */
                            D_8006A8B4[D_80066F10 - 1] =
                                textCursor + 1;
                        }
                    }

                    verticalOffset = 0;
                    horizontalOffset = 0;

                    D_8006706C++;

                    D_8006A8CC[D_8006706C] = textCursor + 1;
                    D_8006ABA8[D_8006706C] =
                        textCursor + 1 - resourceData;

                } else if (characterCode == 0x5E) {
                    /*
                     * Record a run of formatting markers for later
                     * expansion into formatted text.
                     */
                    markerIndex = D_80066FE4;

                    wordStart = textCursor;
                    horizontalOffset += 0xC;

                    D_80067058[markerIndex] = textCursor;
                    D_80067050[markerIndex] = 1;

                    textCursor++;
                    verticalOffset = 0xC;

                    if (*textCursor == 0x5E) {
                        while (*textCursor == 0x5E) {
                            horizontalOffset += 0xC;
                            textCursor++;

                            D_80067050[markerIndex]++;
                            verticalOffset += 0xC;
                        }
                    }

                    D_80066FE4++;

                } else {
                    glyphWidth = D_800636A5[characterCode * 2] & 0xF;

                    horizontalOffset += glyphWidth;
                    verticalOffset += glyphWidth;
                }

                /*
                 * Start a new line when the accumulated horizontal
                 * offset reaches the wrapping threshold.
                 */
                if (horizontalOffset >= 0x1B3) {
                    if (D_80066F10 != 0) {
                        D_8006A8B4[D_80066F10++] = wordStart;
                    }

                    horizontalOffset = verticalOffset;
                    D_8006706C++;
                    lineIndex = D_8006706C;

                    D_8006A8CC[lineIndex] = wordStart;
                    D_8006ABA8[lineIndex] =
                        wordStart - resourceData;
                }
            }

            textCursor++;
        }
    }

    /* Finalise the text-length and line-offset information. */
    D_8006706C++;

    D_8006ABA8[D_8006706C] = textCursor - resourceData;

    D_8006706C -= D_80066F10;

    D_80066EF4 = D_8006ABA8[D_8006706C];

    /*
     * Expand the recorded formatting markers and copy their generated
     * strings into the corresponding positions in the text buffer.
     */
    for (formatIndex = 0; formatIndex < D_80066FE4; formatIndex++) {
        func_800594AC(
            formattedText,
            D_80066EC0,
            D_80066F6C[formatIndex]
        );

        formattedCharIndex = 0;

        while (formattedText[formattedCharIndex] != 0) {
            D_80067058[formatIndex][formattedCharIndex] =
                formattedText[formattedCharIndex];

            formattedCharIndex++;
        }
    }

    D_800670A0 = 5;

    if (D_80067138 != 0 || !(D_800670A0 < D_8006706C)) {
        D_80067098 = D_80066EF4;
    } else {
        D_80067098 = D_8006ABA8[5];
    }

    if (D_80067144 != 0) {
        soundIndex = D_8006703C;

        soundValue = *(short *)(
            (char *)D_80066F20 + soundIndex * 8 + 2
        );

        D_80066F64 = (soundValue * 2) / 5;
    }
}

// https://decomp.me/scratch/vIPgv
//INCLUDE_ASM("asm/nonmatchings/update", func_800161C8);
void func_800161C8(void) {
    int outerIndex;
    int innerIndex;
    int fillValue;
    int *countPtr;
    unsigned char **bufferPtr;
    unsigned char *objectData;

    int pad[4]; /* Preserves the matching 0x28-byte stack frame. */

    outerIndex = 0;

    if (D_80066FE4 > 0) {
        fillValue = 0x5E;
        countPtr = (int *)&D_80067050;
        bufferPtr = (unsigned char **)&D_80067058;

        do {
            innerIndex = 0;

            if (*countPtr > 0) {
                do {
                    (*bufferPtr)[innerIndex] = fillValue;
                    innerIndex++;
                } while (innerIndex < *countPtr);
            }

            countPtr++;
            bufferPtr++;
            outerIndex++;
        } while (outerIndex < D_80066FE4);
    }

    if (D_80067120 != D_800670DC &&
        ((unsigned char *)D_80066F78)[0x3D] != D_800670DC) {
        D_8006711C = 0;

        ((unsigned char *)D_80066F78)[0x40] = 0xF2;
        ((unsigned char *)D_80066F78)[0x3D] = D_800670DC;
        ((unsigned char *)D_80066F78)[0x3F] = 0;

        func_80037C80(D_80066F78);
    }

    D_80066F48 = -1;
    D_800681C8 = 0;

    objectData = *(unsigned char **)D_80066F78;

    D_80066FBC = 0;
    D_80066F5C = -1;
    D_80067100 = 0;

    if (objectData[5] == 2) {
        g_Spyro.m_0x20C = 0x10000002;
    }
}

// https://decomp.me/scratch/h1DT8
//INCLUDE_ASM("asm/nonmatchings/update", func_80016328);
void func_80016328(void) {
    Moby *state3Effect;
    int *state3EffectData;

    Moby *state4Effect;
    int *state4EffectData;

    Moby *state4LateEffect;

    unsigned char *tableEntry;

    Moby *moby;

    Vector3D spawnOffset;
    Vector3D effectPosition;

    int updateState;
    unsigned int stateTimer;
    unsigned int frameOffset;
    int randomOffset;
    int entryIndex;
    int threshold;

    /*
     * Check whether the current text/resource state needs updating.
     */
    if (D_80067120 != D_800670DC) {
        if (D_8006703C == 0xFF) {
            if (D_80066F78->animationState.nextId != D_80067120) {
                D_8006711C = 0;
                D_80066F78->animationProgress = 0xF2;
                D_80066F78->animationState.nextId =
                    (unsigned char)D_80067120;
                D_80066F78->animationState.nextFrame = 0;

                func_80037C80(D_80066F78);
            }
        } else if (
            D_80066F78->animationState.nextId != D_80067120 &&
            D_8006831C == 2 &&
            (unsigned int)(D_800682F4 - 6) < 2
        ) {
            D_8006711C = 0;
            D_80066F78->animationProgress = 0xF2;
            D_80066F78->animationState.nextId =
                (unsigned char)D_80067120;
            D_80066F78->animationState.nextFrame = 0;

            func_80037C80(D_80066F78);
        } else if (
            D_80066F78->animationState.nextId == D_80067120 &&
            (D_8006831C != 2 ||
             (unsigned int)(D_800682F4 - 6) >= 2)
        ) {
            if (D_80066F78->animationState.nextId != D_800670DC) {
                D_8006711C = 0;
                D_80066F78->animationProgress = 0xF2;
                D_80066F78->animationState.nextId =
                    (unsigned char)D_800670DC;
                D_80066F78->animationState.nextFrame = 0;

                func_80037C80(D_80066F78);
            }
        }
    }

    D_80067100 = 1;

    updateState = D_80067134;

    if (updateState == 0) {
        if ((D_80067130 += D_80067018) >= 0x3C) {
            if (D_80067130 >= 0x4C) {
                D_80067130 = 0;
                D_80067134 = 1;
            }
        }
    } else if (updateState == 1) {
        if (D_8006713C != 0) {
            D_80067130 += D_80067018;

            if (D_80066F08 == 0 &&
                (D_800683A4 & 0x5000) != 0) {
                func_80050720(
                    g_SoundTablePtr->pauseMove,
                    0,
                    0
                );

                D_80067130 = 0;
                D_80066F48 = 1 - D_80066F48;
            }

            if ((D_800683A4 & 0x840) != 0 ||
                (D_80066F08 != 0 && (D_800683A4 & 0x810) != 0)) {
                if (D_80066F08 != 0) {
                    func_80050720(
                        g_SoundTablePtr->pauseExit,
                        0,
                        0x80
                    );

                    D_80067134 = 2;
                    D_80067130 = 0;
                } else {
                    func_8003A568(D_80066F78);

                    if (D_8006713C != 0) {
                        func_80015BE4(
                            D_80066F78,
                            D_800670DC,
                            D_80067120
                        );

                        if (D_80066F10 == 0) {
                            D_80066F48 = -1;
                        }
                    } else {
                        func_80050720(
                            g_SoundTablePtr->pauseExit,
                            0,
                            0x80
                        );

                        D_80067134 = 2;
                        D_80067130 = 0;
                    }
                }
            }
        } else {
            if (D_80066F7C != 0 &&
                (D_800683A4 & 0x850) != 0) {
                if (D_80066F10 != 0) {
                    D_8006713C = 1;
                } else if (D_80066FE8 != -1) {
                    func_8003A568(D_80066F78);

                    func_80015BE4(
                        D_80066F78,
                        D_800670DC,
                        D_80067120
                    );
                } else {
                    func_80050720(
                        g_SoundTablePtr->pauseExit,
                        0,
                        0x80
                    );

                    D_80067134 = 2;
                    D_80067130 = 0;
                }
            } else if (D_80067094 != 0) {
                if ((D_800683A4 & 0x840) != 0) {
                    D_800670A0 += 3;

                    if (D_800670A0 >= D_8006706C) {
                        D_80067098 = D_80066EF4;
                    } else {
                        D_80067098 = D_8006ABA8[D_800670A0];
                    }

                    D_80067094 = 0;
                }
            } else {
                if (D_80067138 != 0) {
                    D_80067130 += 2;

                    D_80066EF0 =
                        (D_80067130 * D_80066EF4) / D_80066F64;

                    if ((D_800683A4 & 0x840) != 0) {
                        D_80067138 = 0;
                        D_80068300 = 1;

                        if (D_800670B8 < 5) {
                            D_800670A0 = 5;
                        } else if (D_800670B8 < 8) {
                            D_800670A0 = 8;
                        } else if (D_800670B8 < 0xB) {
                            D_800670A0 = 0xB;
                        }

                        if (D_8006706C <= D_800670A0) {
                            D_80067098 = D_80066EF4;
                        } else {
                            D_80067098 = D_8006ABA8[D_800670A0];
                        }
                    }
                } else {
                    if ((D_80066EF0 += 3,
                         (D_800683A4 & 0x840) != 0)) {
                        D_80066EF0 = D_80067098;
                    }
                }

                if (D_80066EF0 >= D_80066EF4) {
                    D_80066EF0 = D_80066EF4;
                    D_80066F7C = 1;
                } else if (D_80066EF0 >= D_80067098) {
                    D_80066EF0 = D_80067098;
                    D_80067094 = 1;
                } else if (D_8006714C != 0) {
                    threshold = D_8006ABAA[D_800670B8];

                    if (D_80066EF0 >= threshold) {
                        D_80066EF0 = threshold - 1;
                    }
                }
            }
        }
    } else if (updateState == 2) {
        if (D_80067130 == 0) {
            func_8003A568(D_80066F78);

            if (D_80066FBC != 0 && D_80066F94 == 0) {
                func_8003CAFC();
            }
        }

        if ((D_80067130 += D_80067018) >= 0x18) {
            if (D_80066F94 != 0) {
                if (D_80066F94 == 0x71) {
                    D_80067134 = 3;
                } else {
                    D_80067134 = 4;
                }

                D_80067130 = 0;

                if (D_80066F5C != 0) {
                    D_80066F5C = 4;
                } else {
                    D_80066F5C = 3;
                }

                VecCopy(
                    &g_Camera.m_0x60,
                    &g_Spyro.m_Position
                );

                g_Camera.m_0x6C = g_Spyro.m_Vector_0x64.z;

                func_8001ECCC(
                    &g_Camera.m_0x170,
                    (CameraPosition *)((char *)&D_8006163C +
                        D_80066F5C * 0x14),
                    0
                );

                func_8001EE18(
                    &g_Camera.m_CameraPositions[0].pos,
                    &g_Camera.m_Position,
                    &g_Spyro.m_Position
                );

                func_8001EFA8(
                    &g_Camera.m_CameraPositions[0],
                    &g_Camera.m_CameraPositions[0]
                );

                func_8001ECCC(
                    &g_Camera.m_CameraPositions[2],
                    &g_Camera.m_CameraPositions[0],
                    0
                );
            } else if (D_80066FBC != 0) {
                D_80067134 = 5;
                D_80067130 = 0;
            } else {
                func_800161C8();
            }
        }
    } else if (updateState == 3) {
        stateTimer = D_80067130 + 1;
        D_80067130 = stateTimer;

        if (stateTimer == 0x1E) {
            state3Effect = D_800670B4(D_80066F94, D_80066F78);

            state3EffectData = (int *)state3Effect->mobyTag;

            spawnOffset.x = 0x80;
            spawnOffset.y = 0x180;
            spawnOffset.z = 0x180;

            if (D_80066F5C == 4) {
                spawnOffset.y = -0x180;
            }

            state3Effect->state = 1;
            state3Effect->colour.r = 2;
            state3Effect->angle.roll = 0x20;

            moby = D_80066F78;
            state3Effect->unknown = -1;

            func_80041538(moby, 4);

            VecRotateByMatrix(
                &D_80066F78->rotationMatrix,
                &spawnOffset,
                &spawnOffset
            );

            VecAdd(
                &state3Effect->position,
                &spawnOffset,
                &D_80066F78->position
            );

            VecSub(
                &spawnOffset,
                &g_Spyro.m_Position,
                &state3Effect->position
            );

            VecDivide(
                (Vector3D *)state3EffectData,
                &spawnOffset,
                0x64
            );

            state3EffectData[2] = 0x54;
            ((unsigned char *)state3EffectData)[0xC] = 0xFF;

            ((unsigned char *)state3EffectData)[0xD] =
                (unsigned char)(func_80059D2C() & 0x3F);

            func_80050648(state3Effect, 0, 0);

            D_800670FC(4, 0xC, state3Effect, 3);
        } else if (stateTimer == 0x64 && D_80067164 == 0) {
            D_800676D4 = 1;
        } else if (D_80067130 == 0x8C) {
            func_8003CAFC();

            if (stateTimer != 0xD2) {}
        } else if (D_80067130 == 0x96) {
            entryIndex = D_80066F54;

            if (entryIndex >= 0x16) {
                if ((D_80066FF0 & D_80066E72[entryIndex]) != 0) {
                    D_8006B264[entryIndex] = 1;
                    D_80066FF4 = 1;
                }
            }
        } else if (D_80067130 >= 0xD2) {
            func_800161C8();
        }
    } else if (updateState == 4) {
        stateTimer = D_80067130 + 1;
        frameOffset = D_80067130 - 0x13;
        D_80067130 = stateTimer;

        if (frameOffset < 0x3DU) {
            effectPosition.x =
                (((D_80066F78->position.x * 7) +
                  (g_Spyro.m_Position.x * 9)) >> 4);

            effectPosition.y =
                (((D_80066F78->position.y * 7) +
                  (g_Spyro.m_Position.y * 9)) >> 4);

            effectPosition.z = g_Spyro.m_Position.z + 0x1C0;

            func_800328E8(&effectPosition);

            if (D_80067130 < 0x48) {
                state4Effect = D_800670B4(0x81, D_80066F78);

                if (state4Effect != 0) {
                    state4EffectData = (int *)state4Effect->mobyTag;

                    if (D_80067130 == 0x14) {
                        func_80050720(
                            g_SoundTablePtr->unk20,
                            0,
                            0x80
                        );
                    }

                    randomOffset = (func_80059D2C() & 0x1FF) + 0x80;
                    state4Effect->position.x = randomOffset;

                    if ((randomOffset & 1) != 0) {
                        state4Effect->position.x = -randomOffset;
                    }

                    randomOffset =
                        (func_80059D2C() & 0x7FF) + 0x80;
                    state4Effect->position.y = randomOffset;

                    if ((randomOffset & 1) != 0) {
                        state4Effect->position.y = -randomOffset;
                    }

                    state4Effect->position.z = -0x364;

                    VecRotateByMatrix(
                        &g_Spyro.m_RotationMatrix_0x30,
                        &state4Effect->position,
                        &state4Effect->position
                    );

                    VecAdd(
                        &state4Effect->position,
                        &state4Effect->position,
                        &effectPosition
                    );

                    func_80041438(state4Effect);

                    VecSub(
                        (Vector3D *)&state4EffectData[2],
                        &effectPosition,
                        &state4Effect->position
                    );

                    VecDivide(
                        (Vector3D *)&state4EffectData[2],
                        (Vector3D *)&state4EffectData[2],
                        0x10
                    );

                    state4EffectData[1] =
                        func_800502FC(
                            &state4Effect->position,
                            3,
                            6,
                            0x40E0E0
                        );

                    state4EffectData[0] = 0x10;

                    if (state4EffectData[1] == 0) {
                        func_8004132C(state4Effect);
                    }
                }
            } else if (D_80067130 == 0x50) {
                state4LateEffect = D_800670B4(D_80066F94, D_80066F78);

                VecCopy(
                    &state4LateEffect->position,
                    &effectPosition
                );

                state4LateEffect->unknown = -1;

                func_800381EC(state4LateEffect);
                func_80041AB8(state4LateEffect);

                D_800670FC(0xC, 0xC, state4LateEffect, 3);
            }
        } else if (D_80067130 == 0x8C) {
            func_8003CAFC();
        } else if (D_80067130 == 0x96) {
            tableEntry = &D_8006B264[D_80066F54];

            D_80066FF4 = 1;

            if (*tableEntry == 0) {
                *tableEntry = 1;
                D_80067108++;
            }
        } else if (D_80067130 >= 0xC8) {
            func_800161C8();
        }
    } else {
        if ((D_80067130 += 1) == 0x30) {
            func_800161C8();
        }
    }

    /*
     * Apply the common Spyro update flags and finish the update.
     */
    g_Spyro.m_0x20C |= 0x10000002;

    if (D_80067134 != 2) {
        if (D_800681C8 == 1 && D_8006704C != 0) {
            func_80031468(D_80066F78);
        }

        func_8001F1E4(D_80066F78, 0x12);
    }

    func_8001B050(0x3B);
}

// https://decomp.me/scratch/e0p81
//INCLUDE_ASM("asm/nonmatchings/update", func_80017164);
void func_80017164(void) {
    g_DrawUpdateState.field_04 = 0;
    g_DrawUpdateState.field_00 = 0;
    g_DrawUpdateState.field_0C = 0;
    g_DrawUpdateState.field_10 = 0;
    D_800681C8 = 3;
    func_80050AAC();
    D_80068304 = 1;
}

// https://decomp.me/scratch/h710m
//INCLUDE_ASM("asm/nonmatchings/update", func_800171BC);
void func_800171BC(void) {
    func_80017164();
    g_DrawUpdateState.field_04 = 1;
    g_DrawUpdateState.field_00 = 1;
    D_80066F68 = 0xFF;
    D_800670C8 = 1;
    func_8001B3C8(&D_80067414, 0, 0x248);
    func_8001B3C8(&unsavedData, 0, 0x248);
}

// https://decomp.me/scratch/HaqT6
//INCLUDE_ASM("asm/nonmatchings/update", func_8001722C);
void func_8001722C(void) {
    int updatedValue;
    int positionResult;
    int resourceOffset;
    int decreasedFadeValue;
    int timerValue;
    int lookupOffset;
    unsigned char *resourcePtr;
    int *statePointer;
    int *timerPointer;
    int *stateIncrementPointer;
    int *restoreStatePointer;

    statePointer = &g_DrawUpdateState.field_04;

    switch (*statePointer) {
    case 0:
        updatedValue = D_80066F68 + 0x10;
        D_80066F68 = updatedValue;

        if (updatedValue >= 0xFF) {
            D_80066F68 = 0xFF;
            *statePointer = 1;
            return;
        }
        return;

    case 1:
        timerValue = g_DrawUpdateState.field_00;

        if (timerValue != 0) {
            timerValue += 1;
            g_DrawUpdateState.field_00 = timerValue;

            if (g_DrawUpdateState.field_0C != 0) {
                if (timerValue < 0x3C) {
                    D_8006766D = 3;
                } else {
                    D_8006766D = 0;
                }

                func_8005199C(&D_8006766C, D_8006712C);
            }
        }

        if (func_80013690() == 0) {
            timerPointer = &g_DrawUpdateState.field_00;
            timerValue = *timerPointer;

            if (timerValue == 0) {
                lookupOffset = (D_80067118 + 3) * 2;

                func_80013918(
                    D_800682D8,
                    D_8006B294,
                    *(&D_8006B0A8 + lookupOffset),
                    *(&D_8006B0A4 + lookupOffset) +
                        *(&wadHeader.lvl[0].lvl.offset + (D_80066F54 * 4))
                );

                *timerPointer = 1;

                if (g_DrawUpdateState.field_0C != 0) {
                    func_80051D00(&D_8006766C, D_8006712C + 1);
                    D_80067690 = (func_80059D2C() & 0x1F) + 0x14;
                    return;
                }
            } else {
                if ((g_DrawUpdateState.field_0C == 0 && timerValue >= 6) ||
                    timerValue >= 0x50) {
                    func_80030A6C();
                    func_8001C734(D_8006B294);

                    if (D_80069894 >= 0) {
                        positionResult = func_8003EE84(
                            &g_Spyro.m_Position,
                            0x400
                        );

                        if (positionResult != 0) {
                            g_Spyro.m_Position.z = positionResult + 0x164;
                            func_800351D8(0);
                        }
                    }

                    resourceOffset = D_80060140[D_80066F54] * 8;

                    resourcePtr = &D_80066D44[
                        *(int *)((char *)&D_80064DE4 + resourceOffset)
                    ];

                    func_80012C1C(
                        resourcePtr,
                        &resourcePtr[
                            *(unsigned short *)(
                                (char *)&D_80064DE8 + resourceOffset
                            )
                        ],
                        *(unsigned short *)(
                            (char *)&D_80064DEA + resourceOffset
                        )
                    );

                    g_Spyro.m_0x20C = 0x10000002;
                    func_8001B050(0x7B);

                    stateIncrementPointer = &g_DrawUpdateState.field_04;
                    updatedValue = *stateIncrementPointer + 1;
                    *stateIncrementPointer = updatedValue;

                    return;
                }
            }
        }
        break;

    case 2:
        decreasedFadeValue = D_80066F68 - 0x10;
        D_80066F68 = decreasedFadeValue;

        if (decreasedFadeValue <= 0) {
            D_80066F68 = 0;
            D_800681C8 = 0;
            D_80067100 = 0;

            restoreStatePointer = &D_80067414;

            if (*restoreStatePointer == 0) {
                g_Spyro.m_Position.z -= 0x164;

                func_8004C0C8(
                    restoreStatePointer,
                    &g_Spyro.m_Position,
                    g_Spyro.m_Rotation_0x0C.yaw
                );

                g_Spyro.m_Position.z += 0x164;
            }
        }

        g_Spyro.m_0x20C = 0x10000002;
        func_8001B050(0x7B);
        D_80067008 += 1;
        break;
    }
}

// https://decomp.me/scratch/IMDJ4
//INCLUDE_ASM("asm/nonmatchings/update", func_800175A4);
void func_800175A4(void) {
    int var_a0;
    int var_v1;

    g_DrawUpdateState.field_04 = 0;
    g_DrawUpdateState.field_08 = 0;
    g_DrawUpdateState.field_00 = 0;
    g_DrawUpdateState.field_0C = 0;
    var_a0 = 0;
    if (D_80066F90 == 0xB) {
        var_a0 = D_8006B084[0] == 0;
    }
    g_DrawUpdateState.field_10 = var_a0;
    g_DrawUpdateState.field_28 = 0;
    D_800681C8 = 4;
    func_800539A8();
    func_800543A8();
    var_v1 = 0;
    D_80066F60 = 0;
    do {
        if (*(&D_8006470C + var_v1) != 0) {
            D_80066F60 += 1;
        }
        var_v1 += 1;
    } while (var_v1 < 0x14);
    func_80050AAC();
    func_80050720(g_SoundTablePtr->pauseSubPageEntry, 0, 0x40);
    D_80068304 = 1;
}

// https://decomp.me/scratch/DPiIn
//INCLUDE_ASM("asm/nonmatchings/update", func_800176A4);
void func_800176A4(void) {
    int previousValue;
    int menuValue;

    int previousIndex;
    int direction;
    int selectedIndex;
    int entryIndex;

    int soundId;

    int *togglePtr;
    int *field0CPtr;
    int *globalValuePtr;
    unsigned char *toggleBytePtr;

    /*
     * Front-end state machine.
     * field_00 is generally used as a frame counter during transitions.
     * field_08 holds a selection or signed transition direction.
     * field_0C identifies the current interface section or level group.
     * field_24 tracks the phase of multi-stage transitions.
     */
    switch (g_DrawUpdateState.field_04) {
    case 0:
        g_DrawUpdateState.field_00++;

        // Wait for the initial delay before entering the next front-end state.
        if (g_DrawUpdateState.field_00 == 0x20) {
            if (g_DrawUpdateState.field_28 != 0) {
                if (g_DrawUpdateState.field_28 == 2) {
                    g_DrawUpdateState.field_24 = 0;
                    g_DrawUpdateState.field_04 = 8;
                    func_80054318();
                } else {
                    g_DrawUpdateState.field_04 = 3;
                }

                g_DrawUpdateState.field_08 = 1;
                g_DrawUpdateState.field_00 = 1;
                g_DrawUpdateState.field_28 = 0;
            } else {
                g_DrawUpdateState.field_04 = 1;
                g_DrawUpdateState.field_00 = 0;
            }
        }
        break;

    case 1:
        func_800543DC();

        g_DrawUpdateState.field_00++;

        // Allow the interface to settle before accepting controller input.
        if (g_DrawUpdateState.field_00 < 6) {
            break;
        }

        if (g_DrawUpdateState.field_0C != 1 &&
            g_DrawUpdateState.field_0C != 4) {
            previousValue = 5;

            if ((g_DrawUpdateState.field_0C == 0 &&
                 g_DrawUpdateState.field_10 == 0) ||
                g_DrawUpdateState.field_0C == 2) {
                previousValue = 6;
            }

            if (g_DrawUpdateState.field_28 != 0) {
                g_DrawUpdateState.field_00 = 0;
                g_DrawUpdateState.field_08 = 0;
                g_DrawUpdateState.field_28 = 0;
                g_DrawUpdateState.field_04++;
            } else if (g_Pad.state.pressed & 0x1000) {
                if (g_DrawUpdateState.field_0C == 3) {
                    if (g_DrawUpdateState.field_08 == 2) {
                        D_80066D48 = D_8006716C;
                        func_800541D0();
                    } else if (g_DrawUpdateState.field_08 == 3) {
                        func_800541D0();

                        D_8006716C = D_80066D48;
                        D_80066D48 = 10;
                    } else {
                        func_800541D0();
                    }
                } else {
                    func_800541D0();
                }

                g_DrawUpdateState.field_00 = 0;
                g_DrawUpdateState.field_08--;

                if (g_DrawUpdateState.field_08 < 0) {
                    g_DrawUpdateState.field_08 = previousValue - 1;
                }

                if (g_DrawUpdateState.field_0C == 2 &&
                    g_DrawUpdateState.field_08 == 2 &&
                    g_Pad.unk1d == 0) {
                    g_DrawUpdateState.field_08 = 1;
                }
            } else if (g_Pad.state.pressed & 0x4000) {
                if (g_DrawUpdateState.field_0C == 3) {
                    if (g_DrawUpdateState.field_08 == 2) {
                        D_80066D48 = D_8006716C;
                        func_800541D0();
                    } else if (g_DrawUpdateState.field_08 == 1) {
                        func_800541D0();

                        D_8006716C = D_80066D48;
                        D_80066D48 = 10;
                    } else {
                        func_800541D0();
                    }
                } else {
                    func_800541D0();
                }

                g_DrawUpdateState.field_00 = 0;
                g_DrawUpdateState.field_08++;

                if (g_DrawUpdateState.field_08 >= previousValue) {
                    g_DrawUpdateState.field_08 = 0;
                }

                if (g_DrawUpdateState.field_0C == 2 &&
                    g_DrawUpdateState.field_08 == 2 &&
                    g_Pad.unk1d == 0) {
                    g_DrawUpdateState.field_08 = 3;
                }
            }
        }

        if (g_DrawUpdateState.field_0C != 1 &&
            g_DrawUpdateState.field_0C != 4 &&
            (g_Pad.state.pressed & 0x800)) {
            g_DrawUpdateState.field_00 = 0;
            g_DrawUpdateState.field_08 = 0;
            g_DrawUpdateState.field_04++;
            func_800541A0();
            break;
        }

        field0CPtr = &g_DrawUpdateState.field_0C;

        // Main front-end section.
        if (g_DrawUpdateState.field_0C == 0) {
            if (g_Pad.state.pressed & 0x10) {
                g_DrawUpdateState.field_00 = 0;
                g_DrawUpdateState.field_08 = 0;
                g_DrawUpdateState.field_04++;
                func_800541A0();
            } else if (g_Pad.state.pressed & 0x40) {
                g_DrawUpdateState.field_00 = 0;

                if (g_DrawUpdateState.field_08 != 0) {
                    if (g_DrawUpdateState.field_08 == 1) {
                        func_80054318();
                        g_DrawUpdateState.field_04 = 3;
                        g_DrawUpdateState.field_24 = 0;
                        g_DrawUpdateState.field_08 = 1;
                        g_DrawUpdateState.field_00 = 1;
                        break;
                    } else if (g_DrawUpdateState.field_08 == 2) {
                        g_DrawUpdateState.field_0C = 1;
                        g_DrawUpdateState.field_08 = 0;
                        break;
                    } else if (g_DrawUpdateState.field_08 == 3) {
                        func_80054170();
                        g_DrawUpdateState.field_0C = 2;
                        g_DrawUpdateState.field_08 = 0;
                        break;
                    } else if (g_DrawUpdateState.field_08 == 4) {
                        func_80054170();
                        g_DrawUpdateState.field_0C = 3;
                        g_DrawUpdateState.field_08 = 0;
                        break;
                    } else if (g_DrawUpdateState.field_08 == 5) {
                        if (D_80066EE4 != 0) {
                            func_80054170();
                            g_DrawUpdateState.field_0C = 4;
                            g_DrawUpdateState.field_08 = 1;
                            break;
                        } else {
                            func_800541A0();
                            g_DrawUpdateState.field_04++;
                            break;
                        }
                    }
                } else {
                    func_800541A0();
                    g_DrawUpdateState.field_04++;
                    break;
                }
            }

            break;
        }

        // Save/load section.
        if (g_DrawUpdateState.field_0C == 1) {
            if (g_DrawUpdateState.field_08 < 2) {
                if (func_80013690() != 0) {
                    break;
                }

                if (g_DrawUpdateState.field_08 == 0) {
                    func_80013918(
                        D_800682D8,
                        D_80011110,
                        wadHeader.titleOvl.size,
                        wadHeader.titleOvl.offset
                    );
                } else {
                    D_80067E08 = 0;
                    D_80067E0C = 0;
                    D_80067E70 = (unsigned char *)(D_8006B2A8 + 0x1800);
                    func_titlescreen_and_loading_8007CC68();
                }

                field0CPtr[-1]++;
                break;
            }

            selectedIndex = 2;

            if (g_DrawUpdateState.field_08 == selectedIndex) {
                func_titlescreen_and_loading_80077E70();
                break;
            }

            if (func_80013690() != 0) {
                break;
            }

            if (g_DrawUpdateState.field_08 == 3) {
                func_titlescreen_and_loading_8007CCD8();

                globalValuePtr = &D_8006B2A0;

                previousValue = *globalValuePtr;
                *globalValuePtr = D_80069A0C;
                func_800557E4(0);

                D_80066EEC = 8;
                do {
                    func_8001D658();
                } while (D_80066EEC >= 0);

                func_80058EDC(0);
                func_80058EDC(0);

                D_8006B2A0 = previousValue;
                g_DrawUpdateState.field_08++;
            } else {
                g_DrawUpdateState.field_0C = 0;
                g_DrawUpdateState.field_08 = selectedIndex;
                g_DrawUpdateState.field_00 = 0;
            }

            break;
        }

        // General settings.
        if (g_DrawUpdateState.field_0C == 2) {
            if (g_Pad.unk1d == 0 &&
                g_DrawUpdateState.field_08 == 2) {
                g_DrawUpdateState.field_08 = 1;
            }

            if (g_Pad.state.pressed & 0xA040) {
                if (g_DrawUpdateState.field_08 == 0) {
                    func_80054210();

                    togglePtr = &D_800676A0;
                    g_DrawUpdateState.field_00 = 0;
                    *togglePtr = 1 - *togglePtr;

                    break;
                }

                if (g_DrawUpdateState.field_08 == 1) {
                    func_80054210();

                    toggleBytePtr = &D_800698BA;
                    *toggleBytePtr = 1 - *toggleBytePtr;

                    func_8001FA24();
                    D_800646B2 = 1;
                    break;
                }

                if (g_DrawUpdateState.field_08 == 2) {
                    func_80054210();

                    g_Pad.vibrationMode = 1 - g_Pad.vibrationMode;

                    if (g_Pad.vibrationMode != 0) {
                        g_Pad.unk3[0] = 0xF;
                    }

                    break;
                }

                if (g_DrawUpdateState.field_08 == 3) {
                    if (D_80067060 < 0x10 &&
                        (g_Pad.state.pressed & 0x2000)) {
                        D_80067060 = D_80067060 + 1;
                        D_80067140 = 1;
                        func_80054210();
                    } else if (D_80067060 >= -0xF) {
                        if (g_Pad.state.pressed & 0x8000) {
                            D_80067060 = D_80067060 - 1;
                            D_80067140 = 1;
                            func_80054210();
                        }
                    }

                    D_8006998C = D_80069A00 = D_80067060;
                    D_8006418A = D_80067060 + 0x10;
                    break;
                }

                if (g_DrawUpdateState.field_08 == 4) {
                    if (D_80067064 < 0x10 &&
                        (g_Pad.state.pressed & 0x2000)) {
                        D_80067064++;
                        D_80067140 = 1;
                        func_80054210();
                    } else if (D_80067064 > 0 &&
                               (g_Pad.state.pressed & 0x8000)) {
                        D_80067064--;
                        D_80067140 = 1;
                        func_80054210();
                    }

                    D_8006998E = D_80069A02 = D_80067064;
                    D_8006418B = D_80067064 + 0x10;
                    break;
                }

                if (g_DrawUpdateState.field_08 == 5 &&
                    (g_Pad.state.pressed & 0x40)) {
                    func_800541A0();
                    g_DrawUpdateState.field_0C = 0;
                    g_DrawUpdateState.field_08 = 3;
                }
            } else if (g_Pad.state.pressed & 0x10) {
                func_800541A0();
                g_DrawUpdateState.field_0C = 0;
                g_DrawUpdateState.field_08 = 3;
                g_DrawUpdateState.field_00 = 0;
            }

            break;
        }

        // Sound settings.
        if (g_DrawUpdateState.field_0C == 3) {
            if (g_Pad.state.pressed & 0xA040) {
                g_DrawUpdateState.field_00 = 0;

                if (g_DrawUpdateState.field_08 == 0) {
                    func_80054210();
                    D_80067144 = 1 - D_80067144;
                } else if (g_DrawUpdateState.field_08 == 1) {
                    if (D_80066D48 < 10 &&
                        (g_Pad.state.pressed & 0x2000)) {
                        D_80066D48 = D_80066D48 + 1;
                    } else if (D_80066D48 != 0 &&
                               (g_Pad.state.pressed & 0x8000)) {
                        D_80066D48 = D_80066D48 - 1;
                    } else {
                        break;
                    }

                    func_80054210();
                } else if (g_DrawUpdateState.field_08 == 2) {
                    soundId = -1;

                    // Adjust the sound-effect level and preview the change.
                    if (D_80066D4C < 10 &&
                        (g_Pad.state.pressed & 0x2000)) {
                        D_80066D4C = D_80066D4C + 1;

                        soundId = func_80050720(
                            g_SoundTablePtr->changeOption,
                            nullptr,
                            0
                        );
                    } else if (D_80066D4C != 0 &&
                               (g_Pad.state.pressed & 0x8000)) {
                        D_80066D4C = D_80066D4C - 1;

                        soundId = func_80050720(
                            g_SoundTablePtr->changeOption,
                            nullptr,
                            0
                        );
                    }

                    if (soundId >= 0) {
                        func_80050CF4(
                            soundId,
                            ((D_80066D4C * 3) << 10) / 10
                        );
                    }

                    D_80068314 = (D_80066D4C * 0x3FFF) / 10;
                    break;
                } else if (g_DrawUpdateState.field_08 == 3) {
                    func_80054210();
                    D_80066D50 = 1 - D_80066D50;
                    break;
                } else {
                    if (g_DrawUpdateState.field_08 == 4 &&
                        (g_Pad.state.pressed & 0x40)) {
                        g_DrawUpdateState.field_0C = 0;
                        g_DrawUpdateState.field_08 = g_DrawUpdateState.field_08;
                        func_800541A0();
                    }
                }
            } else if (g_Pad.state.pressed & 0x10) {
                g_DrawUpdateState.field_0C = 0;
                g_DrawUpdateState.field_08 = 4;
                g_DrawUpdateState.field_00 = 0;
                func_800541A0();
            }

            break;
        }

        if (g_DrawUpdateState.field_0C == 4) {
            if (g_Pad.state.pressed & 0xA000) {
                func_80054210();

                g_DrawUpdateState.field_00 = 0;
                g_DrawUpdateState.field_08 = 1 - g_DrawUpdateState.field_08;
            } else if ((g_Pad.state.pressed & 0x40) &&
                       g_DrawUpdateState.field_08 == 0) {
                g_DrawUpdateState.field_00 = 0;
                g_DrawUpdateState.field_04++;
                func_800541A0();
            } else if (g_Pad.state.pressed & 0x50) {
                g_DrawUpdateState.field_0C = 0;
                g_DrawUpdateState.field_08 = 5;
                g_DrawUpdateState.field_00 = 0;
                func_800541A0();
            }

            break;
        }

        break;

    case 2:
        g_DrawUpdateState.field_00++;

        if (g_DrawUpdateState.field_00 < 0x11) {
            break;
        }

        if (g_DrawUpdateState.field_0C == 0) {
            if (g_DrawUpdateState.field_08 == 5) {
                if (D_80069894 != -1) {
                    D_80066F8C();
                } else {
                    menuValue = D_80066F90;

                    if ((menuValue / 10) * 10 == menuValue - 6) {
                        if (menuValue == 0x1A) {
                            menuValue = 5;
                        } else if (menuValue == 0x2E) {
                            menuValue = 9;
                        } else {
                            menuValue = 0xD;
                        }

                        func_80019230(menuValue);
                        g_DrawUpdateState.field_30 = 1;
                        g_DrawUpdateState.field_10 = 1;
                        D_80066EEC = 0;
                    } else {
                        func_80019928(-1);
                    }
                }
            } else {
                D_800681C8 = 0;
                D_80068304 = 0;
            }
        } else if (g_DrawUpdateState.field_0C == 4) {
            func_8001A6F8();
        } else {
            D_800681C8 = 0;
            D_80068304 = 0;
        }

        break;

    case 3:
        // Transition into or out of the level-group selection.
        g_DrawUpdateState.field_00 += g_DrawUpdateState.field_08;

        if (g_DrawUpdateState.field_24 == 0) {
            if (g_DrawUpdateState.field_00 == 0) {
                g_DrawUpdateState.field_04 = 1;
                g_DrawUpdateState.field_0C = 0;
                g_DrawUpdateState.field_08 = 1;
                g_DrawUpdateState.field_00 = 0;
                break;
            }

            if (g_DrawUpdateState.field_00 == 12 &&
                g_DrawUpdateState.field_08 == 1) {
                func_80054318();
                break;
            }

            if (g_DrawUpdateState.field_00 < 0x18) {
                break;
            }

            if (func_80013690() != 0) {
                g_DrawUpdateState.field_00 = 0x18;
                break;
            }

            func_80054318();
            func_8004DE1C(0);

            g_DrawUpdateState.field_24 = 1;
            g_DrawUpdateState.field_00 = 0;
            break;
        }

        if (g_DrawUpdateState.field_24 == 1) {
            if (g_DrawUpdateState.field_00 % 12 != 0) {
                break;
            }

            func_80054318();

            if (func_80013690() != 0) {
                break;
            }

            if (g_DrawUpdateState.field_08 == 1) {
                func_8004DEE8();

                g_DrawUpdateState.field_2C = 1;
                g_DrawUpdateState.field_24 = 2;
                g_DrawUpdateState.field_00 = 0;

                if (D_80066F54 >= 9) {
                    g_DrawUpdateState.field_0C = 1;
                }

                if (D_80066F54 >= 0x15) {
                    g_DrawUpdateState.field_0C = 2;
                }

                // Locate the selected level in the level table.
                g_DrawUpdateState.field_14 = 0;

                while (g_DrawUpdateState.field_14 < 0x20 &&
                       D_80063EA0[g_DrawUpdateState.field_14] != D_80066F54) {
                    g_DrawUpdateState.field_14++;
                }

                if (D_80066F90 == 0x41) {
                    g_DrawUpdateState.field_14 = 0x15;
                }

                g_DrawUpdateState.field_14 -=
                    *((unsigned char *)&D_80066E64 + g_DrawUpdateState.field_0C);
            } else {
                func_8004DD94();

                g_DrawUpdateState.field_24 = 0;
                g_DrawUpdateState.field_00 = 0x17;
                g_DrawUpdateState.field_0C = 0;
            }

            break;
        }

        if (g_DrawUpdateState.field_00 == 0) {
            func_80054318();
            g_DrawUpdateState.field_24 = 1;
            g_DrawUpdateState.field_00 = 0x17;
            break;
        }

        if (g_DrawUpdateState.field_00 == 0xC &&
            g_DrawUpdateState.field_08 == -1) {
            func_80054318();
            break;
        }

        if (g_DrawUpdateState.field_00 == 0x18) {
            g_DrawUpdateState.field_04 = 4;
            g_DrawUpdateState.field_08 = 0;
        }
        break;

    case 4:
        if (g_DrawUpdateState.field_08 == 0) {
            g_DrawUpdateState.field_00++;

            if (g_Pad.state.pressed & 0x810) {
                if (g_Pad.state.pressed & 0x800) {
                    g_DrawUpdateState.field_28 = 1;
                }

                func_80054318();

                g_DrawUpdateState.field_04 = 3;
                g_DrawUpdateState.field_24 = 2;
                g_DrawUpdateState.field_08 = -1;
                g_DrawUpdateState.field_00 = 0x17;
                break;
            }

            if (g_Pad.state.pressed & 0x8000) {
                if (g_DrawUpdateState.field_0C <= 0) {
                    break;
                }

                g_DrawUpdateState.field_0C--;
                g_DrawUpdateState.field_14 = -1;
                g_DrawUpdateState.field_08 = -1;
                g_DrawUpdateState.field_00 = 0x17;
                func_80054318();
                break;
            }

            if (g_Pad.state.pressed & 0x2000) {
                if (g_DrawUpdateState.field_0C < 2 &&
                    D_8006B084[
                        *((unsigned char *)&D_80066E65 + g_DrawUpdateState.field_0C)
                    ] != 0) {
                    g_DrawUpdateState.field_14 = -1;
                    g_DrawUpdateState.field_08 = 1;
                    g_DrawUpdateState.field_00 = 1;
                    func_80054318();
                } else if (D_80066F60 != 0 && D_800646AE != 0) {
                    g_DrawUpdateState.field_04 = 10;
                    g_DrawUpdateState.field_00 = 0;
                    g_DrawUpdateState.field_08 = 1;
                    g_DrawUpdateState.field_24 = 0;
                    func_80054318();
                }

                break;
            }

            // Move through the available levels in the current group.
            if (g_Pad.state.pressed & 0x5000) {
                previousIndex = g_DrawUpdateState.field_14;
                direction = (g_Pad.state.pressed & 0x1000) ? -1 : 1;

                do {
                    g_DrawUpdateState.field_14 += direction;

                    // Wrap around at either end of the current group.
                    if (g_DrawUpdateState.field_14 < 0) {
                        g_DrawUpdateState.field_14 =
                            D_80066E60[g_DrawUpdateState.field_0C] - 1;
                    }

                    if (g_DrawUpdateState.field_14 >=
                        D_80066E60[g_DrawUpdateState.field_0C]) {
                        g_DrawUpdateState.field_14 = 0;
                    }

                    // Skip entries that are not available.
                } while (D_8006B084[
                    D_80063EA0[
                        *((unsigned char *)&D_80066E64 + g_DrawUpdateState.field_0C) +
                        g_DrawUpdateState.field_14
                    ]
                ] == 0);

                if (g_DrawUpdateState.field_14 != previousIndex) {
                    func_800541D0();
                    g_DrawUpdateState.field_00 = 0;
                }

                break;
            }

            if (g_Pad.state.pressed & 0x40) {
                g_DrawUpdateState.field_04 = 5;
                g_DrawUpdateState.field_00 = 0;
                g_DrawUpdateState.field_08 = 1;
                g_DrawUpdateState.field_24 = 0;

                g_DrawUpdateState.field_18 =
                    D_80063EA0[
                        *((unsigned char *)&D_80066E64 + g_DrawUpdateState.field_0C) +
                        g_DrawUpdateState.field_14
                    ];

                func_80054318();
            }

            break;
        }

        // Complete the transition between level groups.
        g_DrawUpdateState.field_00 += g_DrawUpdateState.field_08;

        if (g_DrawUpdateState.field_00 == 0) {
            g_DrawUpdateState.field_08 = 0;
            g_DrawUpdateState.field_14 = 0;
        } else if (g_DrawUpdateState.field_00 == 0x18) {
            g_DrawUpdateState.field_08 = 0;
            g_DrawUpdateState.field_14 = 0;
            g_DrawUpdateState.field_0C++;
        }

        break;

    case 5:
    case 7:
        // Handle the transition to or from a selected level.
        g_DrawUpdateState.field_00 += g_DrawUpdateState.field_08;

        if (g_DrawUpdateState.field_24 == 0) {
            if (g_DrawUpdateState.field_00 == 0) {
                if (g_DrawUpdateState.field_04 == 5) {
                    g_DrawUpdateState.field_04 = 4;
                    g_DrawUpdateState.field_08 = 0;
                } else {
                    g_DrawUpdateState.field_04 = 6;
                }
                break;
            }

            if (g_DrawUpdateState.field_00 == 12 &&
                g_DrawUpdateState.field_08 == 1) {
                func_80054318();
                break;
            }

            if (g_DrawUpdateState.field_00 < 0x18) {
                break;
            }

            if (func_80013690() != 0) {
                g_DrawUpdateState.field_00 = 0x18;
                break;
            }

            func_80054318();

            if (g_DrawUpdateState.field_04 == 7) {
                g_DrawUpdateState.field_18 =
                    D_80063EA0[g_DrawUpdateState.field_20];
            }

            func_8004DE1C(g_DrawUpdateState.field_18 + 1);
            g_DrawUpdateState.field_24 = 1;
            g_DrawUpdateState.field_00 = 0;
            break;
        }

        if (g_DrawUpdateState.field_24 == 1) {
            if (g_DrawUpdateState.field_00 % 12 != 0) {
                break;
            }

            func_80054318();

            if (func_80013690() != 0) {
                break;
            }

            func_8004DEE8();

            if (g_DrawUpdateState.field_08 == 1) {
                g_DrawUpdateState.field_24 = 2;
                g_DrawUpdateState.field_00 = 0;
            } else {
                g_DrawUpdateState.field_2C = 1;
                g_DrawUpdateState.field_24 = 0;
                g_DrawUpdateState.field_00 = 0x17;
            }

            if (g_DrawUpdateState.field_08 != 1 && g_DrawUpdateState.field_04 != 7) {
                break;
            }

            g_DrawUpdateState.field_2C = 2;

            // Find the nearest available level before the current selection.
            g_DrawUpdateState.field_1C = -1;

            for (entryIndex =
                     *((unsigned char *)&D_80066E64 + g_DrawUpdateState.field_0C) +
                     g_DrawUpdateState.field_14 - 1;
                 entryIndex >= 0;
                 entryIndex--) {
                if (D_8006B084[D_80063EA0[entryIndex]] != 0) {
                    g_DrawUpdateState.field_1C = entryIndex;
                    break;
                }
            }

            // Find the nearest available level after the current selection.
            g_DrawUpdateState.field_20 = -1;

            for (entryIndex =
                     *((unsigned char *)&D_80066E64 + g_DrawUpdateState.field_0C) +
                     g_DrawUpdateState.field_14 + 1;
                 entryIndex < 0x1C;
                 entryIndex++) {
                if (D_8006B084[D_80063EA0[entryIndex]] != 0) {
                    g_DrawUpdateState.field_20 = entryIndex;
                    break;
                }
            }

            return;
        }

        if (g_DrawUpdateState.field_00 <= 0) {
            if (g_DrawUpdateState.field_28 != 0) {
                func_80054318();
                g_DrawUpdateState.field_04 = 3;
                g_DrawUpdateState.field_24 = 1;
                g_DrawUpdateState.field_00 = 0x17;
                break;
            }

            if (func_80013690() != 0) {
                g_DrawUpdateState.field_00 = 0;
                break;
            }

            func_80054318();

            if (g_DrawUpdateState.field_04 == 7) {
                g_DrawUpdateState.field_18 =
                    D_80063EA0[g_DrawUpdateState.field_1C];

                func_8004DE1C(g_DrawUpdateState.field_18 + 1);
            } else {
                func_8004DE1C(0);
            }

            g_DrawUpdateState.field_24 = 1;
            g_DrawUpdateState.field_00 = 0x17;
        } else {
            if (g_DrawUpdateState.field_00 == 12 &&
                g_DrawUpdateState.field_08 == -1) {
                func_80054318();
                break;
            }

            if (g_DrawUpdateState.field_00 != 0x18) {
                break;
            } else {
                g_DrawUpdateState.field_04 = 6;
            }
        }

        break;

    case 6:
        g_DrawUpdateState.field_00++;
        selectedIndex = 0;

        // Handle selection of the previous or next available level.
        if (g_Pad.state.pressed & 0x810) {
            if (g_Pad.state.pressed & 0x800) {
                g_DrawUpdateState.field_28 = 1;
            }

            func_80054318();

            g_DrawUpdateState.field_04 = 5;
            g_DrawUpdateState.field_00 = 0x17;
            g_DrawUpdateState.field_08 = -1;
            g_DrawUpdateState.field_24 = 2;
        } else if (g_DrawUpdateState.field_1C >= 0 &&
                   (g_Pad.state.pressed & 0x8000)) {
            selectedIndex = g_DrawUpdateState.field_1C;

            g_DrawUpdateState.field_04 = 7;
            g_DrawUpdateState.field_00 = 0x17;
            g_DrawUpdateState.field_08 = -1;
            g_DrawUpdateState.field_24 = 2;

            func_80054318();
        } else if (g_DrawUpdateState.field_20 >= 0 &&
                   (g_Pad.state.pressed & 0x2000)) {
            selectedIndex = g_DrawUpdateState.field_20;

            g_DrawUpdateState.field_04 = 7;
            g_DrawUpdateState.field_00 = 0;
            g_DrawUpdateState.field_08 = 1;
            g_DrawUpdateState.field_24 = 0;

            func_80054318();
        }

        if (g_DrawUpdateState.field_04 == 7) {
            // Convert the selected table index into a group and local index.
            if (selectedIndex >= D_80066E66) {
                g_DrawUpdateState.field_0C = 2;
            } else if (selectedIndex >= D_80066E65) {
                g_DrawUpdateState.field_0C = 1;
            } else {
                g_DrawUpdateState.field_0C = 0;
            }

            g_DrawUpdateState.field_14 =
                selectedIndex -
                *((unsigned char *)&D_80066E64 + g_DrawUpdateState.field_0C);
        }
        break;

    case 8:
        func_level_65_8006F884();
        break;

    case 9:
        func_level_65_8006FA78();
        break;

    case 10:
        // Handle the transition to the fixed level at index 0x1F.
        g_DrawUpdateState.field_00 += g_DrawUpdateState.field_08;

        if (g_DrawUpdateState.field_24 == 0) {
            if (g_DrawUpdateState.field_00 == 0) {
                g_DrawUpdateState.field_04 = 4;
                g_DrawUpdateState.field_08 = 0;
                break;
            }

            if (g_DrawUpdateState.field_00 == 0xC &&
                g_DrawUpdateState.field_08 == 1) {
                func_80054318();
                break;
            }

            if (g_DrawUpdateState.field_00 < 0x18) {
                break;
            }

            if (func_80013690() != 0) {
                g_DrawUpdateState.field_00 = 0x18;
                break;
            }

            func_80054318();

            g_DrawUpdateState.field_18 = 0x1F;
            func_8004DE1C(0x1F);

            g_DrawUpdateState.field_24 = 1;
            g_DrawUpdateState.field_00 = 0;
            break;
        }

        if (g_DrawUpdateState.field_24 == 1) {
            if (g_DrawUpdateState.field_00 % 12 == 0) {
                func_80054318();

                if (func_80013690() == 0) {
                    func_8004DEE8();

                    if (g_DrawUpdateState.field_08 == 1) {
                        g_DrawUpdateState.field_2C = 2;
                        g_DrawUpdateState.field_24 = 2;
                        g_DrawUpdateState.field_00 = 0;
                        g_DrawUpdateState.field_0C = 0;
                    } else {
                        g_DrawUpdateState.field_2C = 1;
                        g_DrawUpdateState.field_24 = 0;
                        g_DrawUpdateState.field_00 = 0x17;
                    }
                }
            }

            break;
        }

        if (g_DrawUpdateState.field_00 <= 0) {
            if (g_DrawUpdateState.field_28 != 0) {
                func_80054318();
                g_DrawUpdateState.field_04 = 3;
                g_DrawUpdateState.field_24 = 1;
                g_DrawUpdateState.field_00 = 0x17;
                break;
            }

            if (func_80013690() != 0) {
                g_DrawUpdateState.field_00 = 0;
                break;
            }

            func_80054318();
            func_8004DE1C(0);

            g_DrawUpdateState.field_00 = 0x17;
            g_DrawUpdateState.field_24 = 1;
            g_DrawUpdateState.field_0C = 2;
            break;
        }

        if (g_DrawUpdateState.field_00 == 12 &&
            g_DrawUpdateState.field_08 == -1) {
            func_80054318();
            break;
        }

        if (g_DrawUpdateState.field_00 == 0x18) {
            g_DrawUpdateState.field_04 = 11;
            g_DrawUpdateState.field_08 = 0;
        }

        break;

    case 11:
        if (g_DrawUpdateState.field_08 == 0) {
            g_DrawUpdateState.field_00++;

            if (g_Pad.state.pressed & 0x810) {
                if (g_Pad.state.pressed & 0x800) {
                    g_DrawUpdateState.field_28 = 1;
                }

                func_80054318();

                g_DrawUpdateState.field_04 = 10;
                g_DrawUpdateState.field_00 = 0x17;
                g_DrawUpdateState.field_08 = -1;
                g_DrawUpdateState.field_24 = 2;
            } else if (g_Pad.state.pressed & 0x8000) {
                if (g_DrawUpdateState.field_0C == 0) {
                    func_80054318();

                    g_DrawUpdateState.field_04 = 10;
                    g_DrawUpdateState.field_00 = 0x17;
                    g_DrawUpdateState.field_08 = -1;
                    g_DrawUpdateState.field_24 = 2;
                } else {
                    g_DrawUpdateState.field_0C--;
                    g_DrawUpdateState.field_08 = -1;
                    g_DrawUpdateState.field_00 = 0x17;
                    func_80054318();
                }
            } else if (g_Pad.state.pressed & 0x2000) {
                if (g_DrawUpdateState.field_0C == 0 &&
                    D_80066F60 >= 0xB) {
                    g_DrawUpdateState.field_08 = 1;
                    g_DrawUpdateState.field_00 = 1;
                    func_80054318();
                }
            } else if (g_Pad.state.pressed & 0x40) {
                if (D_80066F60 >= 8) {
                    D_800698BC = 0xFF;
                    func_80019230(0);
                }
            }

            break;
        }

        g_DrawUpdateState.field_00 += g_DrawUpdateState.field_08;

        if (g_DrawUpdateState.field_00 == 0) {
            g_DrawUpdateState.field_08 = 0;
            g_DrawUpdateState.field_14 = 0;
        } else if (g_DrawUpdateState.field_00 == 0x18) {
            g_DrawUpdateState.field_08 = 0;
            g_DrawUpdateState.field_14 = 0;
            g_DrawUpdateState.field_0C++;
        }

        break;

    default:
        break;
    }
}

// https://decomp.me/scratch/LCVQN
//INCLUDE_ASM("asm/nonmatchings/update", func_80019230);
void func_80019230(int arg0) {
    int var_a0;

    var_a0 = arg0;
    D_800681C8 = 5;
    g_DrawUpdateState.field_04 = 0;
    g_DrawUpdateState.field_00 = 0;
    g_DrawUpdateState.field_30 = 0;
    g_DrawUpdateState.field_10 = (int) *(&D_80063264 + var_a0);
    D_80066EEC = (int) *(&D_80063250 + var_a0);
    if ((var_a0 == 7) && (D_8006B08D != 0)) {
        var_a0 = 9;
    }
    if ((var_a0 == 0xB) && (D_8006B099 != 0)) {
        var_a0 = 0xD;
    }
    g_DrawUpdateState.field_08 = var_a0;
    if (var_a0 != 0) {
        D_80066F90 = (int) *(&D_8006323C + var_a0);
    }
    D_80067E04 = 0;
    D_80069941 = 0;
    D_80069942 = 0;
    D_80069943 = 0;
    D_800699B5 = 0;
    D_800699B6 = 0;
    D_800699B7 = 0;
    D_80066FD0 = D_80066F54;
    func_8004D158(0x1C000);
    func_80050AAC();
    D_80068304 = 1;
}

// https://decomp.me/scratch/0uHqs
//INCLUDE_ASM("asm/nonmatchings/update", func_80019364);
void func_80019364(void) {
    short imageRect[4];
    short *processedFlagPtr;
    short sourceValue;

    int loadingState;
    int loadingSubstate;
    int *loadingStatePtr;
    int *loadingModePtr;
    unsigned char *savedStateBytePtr;

    int sourceOffset;
    int recordAddress;
    int recordEndAddress;
    int flagValue;

    loadingState = g_DrawUpdateState.field_04;

    switch (loadingState) {
    case 0:
        if (g_DrawUpdateState.field_00 == 0) {
            func_80013810(
                D_800682D8,
                D_80011110 + D_800670C4,
                0x16800,
                wadHeader.titleMdls.offset +
                    g_DrawUpdateState.field_08 * 0x16800 +
                    D_80067118 * 0x195000
            );

            imageRect[0] = 0x200;
            imageRect[1] = 0;
            imageRect[2] = 0x180;
            imageRect[3] = 0x78;

            func_800559F8(imageRect, D_80011110 + D_800670C4);
            func_800557E4(0);
        }

        g_DrawUpdateState.field_00++;

        if (g_DrawUpdateState.field_00 == 11 &&
            D_80063278[g_DrawUpdateState.field_08] != 0) {
            while (D_80066EEC < 2) {
                func_8001D658();
            }

            while (D_80067E04 >= 0) {
                func_titlescreen_and_loading_800709FC();
            }
        }

        if (g_DrawUpdateState.field_00 <= 0xD) {
            return;
        }

        g_DrawUpdateState.field_04++;
        break;

    case 1:
        if (D_800698BC == 0xFF) {
            func_80013810(
                D_800682D8,
                D_80011110,
                wadHeader.cutscene[0].lvl.size,
                wadHeader.cutscene[0].lvl.offset
            );
            g_DrawUpdateState.field_08 = 0x12;
        } else if (D_80067178 != 0 && g_DrawUpdateState.field_08 == 0x11) {
            while (D_80066EEC < 2) {
                func_8001D658();
            }

            func_titlescreen_and_loading_80077374(0);
        } else {
            if (D_80066F90 < 0x46) {
                while (D_80066EEC >= 0) {
                    func_8001D658();
                }
            } else {
                while (D_80066EEC < 5) {
                    func_8001D658();
                }

                while (func_80013690() != 0) {
                }

                D_8006B290 = func_titlescreen_and_loading_8006FA98(
                    D_8006B28C
                );
                func_8001C5EC();
            }
        }

        loadingStatePtr = &g_DrawUpdateState.field_04;
        (*loadingStatePtr)++;
        break;

    case 2:
        loadingSubstate = g_DrawUpdateState.field_08;

        switch (loadingSubstate) {
        case 0:
        case 3:
        case 5:
        case 9:
        case 13:
            loadingModePtr = &g_DrawUpdateState.field_30;

            if (*loadingModePtr == 2) {
                func_8001AC40(1);
                break;
            } else {
                func_800171BC();
            }

            if (*loadingModePtr == 1) {
                g_DrawUpdateState.field_10 = 1;
            }
            break;

        case 1:
            func_titlescreen_and_loading_80073E48(2);
            break;

        case 2:
            func_titlescreen_and_loading_80073E48(3);
            break;

        case 4:
            func_titlescreen_and_loading_80073E48(4);
            break;

        case 6:
            func_titlescreen_and_loading_80073E48(5);
            break;

        case 7:
            func_titlescreen_and_loading_80073E48(6);
            break;

        case 8:
            func_titlescreen_and_loading_80073E48(7);
            break;

        case 10:
            if (D_80066F90 == 0x2E) {
                func_800171BC();
            } else {
                func_titlescreen_and_loading_80073E48(8);
            }
            break;

        case 11:
            func_titlescreen_and_loading_80073E48(9);
            break;

        case 12:
            func_titlescreen_and_loading_80073E48(10);
            break;

        case 14:
            if (D_80066F90 == 0x42) {
                func_800171BC();
            } else {
                func_titlescreen_and_loading_80073E48(0xB);
            }
            break;

        case 15:
            processedFlagPtr = &D_80064706;

            if (*processedFlagPtr == 0) {
                flagValue = 1;

                recordAddress = (int)processedFlagPtr - 0x94;
                sourceOffset = 0;
                recordEndAddress = (int)processedFlagPtr + 8;

                do {
                    sourceValue = *(short *)((char *)&D_80064670 + sourceOffset);

                    if (sourceValue != 0) {
                        if (*(short *)recordAddress == flagValue) {
                            D_800670CC += sourceValue;
                        } else if (*(short *)recordAddress == 0) {
                            *(short *)recordAddress = flagValue;
                        }
                    }

                    recordAddress += 4;
                    sourceOffset += 4;
                } while (recordAddress < recordEndAddress);

                D_80064706 = 1;
            }

            func_titlescreen_and_loading_80073E48(0xC);
            break;

        case 16:
            func_800171BC();
            break;

        case 17:
            if (D_80067178 == 0) {
                func_800171BC();
            } else {
                func_8001AAA4();
            }
            break;

        case 18:
            D_guidebook_8006D2B8();

            savedStateBytePtr = &D_800698BC;
            *savedStateBytePtr = D_80066F90;

            func_80019230(0);

            D_80066EEC = 0;
            D_80066F90 = *savedStateBytePtr;
            *savedStateBytePtr = 0;
            break;
        }
        break;
    }
}

// https://decomp.me/scratch/cLZw3
//INCLUDE_ASM("asm/nonmatchings/update", func_80019928);
void func_80019928(int index) {
    Vector3D transitionOffset;
    int transitionAngle;
    int referenceAngle;
    int angleDelta;

    if (index >= 0) {
        // Determine the transition direction relative to Spyro.
        transitionAngle = Atan2(
            D_80066F00[index].field_30.x -
                D_80066F00[index].field_00.x,
            D_80066F00[index].field_30.y -
                D_80066F00[index].field_00.y,
            1
        );

        referenceAngle = Atan2(
            g_Spyro.m_Position.x -
                D_80066F00[index].position.x,
            g_Spyro.m_Position.y -
                D_80066F00[index].position.y,
            1
        );

        angleDelta = AngleDifference12Bit(transitionAngle, referenceAngle);

        // Choose one of the two perpendicular transition directions.
        transitionAngle = (angleDelta < 0)
            ? (transitionAngle - 0x400) & 0xFFF
            : (transitionAngle + 0x400) & 0xFFF;

        transitionOffset.x = Cos(transitionAngle) >> 1;
        transitionOffset.y = Sin(transitionAngle) >> 1;
        transitionOffset.z = -0x3E8;

        // Set up the transition position and camera endpoints.
        VecAdd(
            &D_8006B2B8.position,
            &D_80066F00[index].position,
            &transitionOffset
        );

        VecCopy(
            &D_8006B2B8.offset,
            &transitionOffset
        );

        transitionOffset.x = -transitionOffset.x >> 2;
        transitionOffset.y = -transitionOffset.y >> 2;

        VecCopy(
            &D_8006B2B8.cameraStart,
            &g_Camera.m_Position
        );

        VecAdd(
            &D_8006B2B8.cameraEnd,
            &D_80066F00[index].position,
            &transitionOffset
        );

        D_8006B2B8.cameraRotationZ = g_Camera.m_Rotation.z;
        D_8006B2B8.angle = transitionAngle;

        referenceAngle = Atan2(
            D_80066F00[index].position.x - g_Camera.m_Position.x,
            D_80066F00[index].position.y - g_Camera.m_Position.y,
            1
        );

        VecSub(
            &transitionOffset,
            &D_8006B2B8.cameraStart,
            &D_8006B2B8.cameraEnd
        );

        angleDelta = AngleDistance12Bit(transitionAngle, referenceAngle);

        // Scale the angular distance by the camera travel distance.
        D_8006B2B8.angleDistance =
            (angleDelta * VecMagnitude(&transitionOffset, 0)) >> 11;

        if (D_8006B2B8.angleDistance < 0x190) {
            D_8006B2B8.angleDistance = 0;
        }

        D_8006B2B4 = index;
        D_8006B2F8 = 0;

        if (D_80066EE4 == 0) {
            D_8006715C = D_80064B84[D_80066F54];
        } else {
            D_8006715C = D_80066F00[index].field_42;
        }

        g_DrawUpdateState.field_0C = 0;
    } else {
        D_8006715C = D_80064B84[D_80066F54];
        g_DrawUpdateState.field_0C = 1;
    }

    // Reset the remaining draw/update state.
    D_8006B2FC = 0;
    g_DrawUpdateState.field_04 = 0;
    g_DrawUpdateState.field_00 = 0;
    D_80066EEC = 0;
    D_80067E04 = 0;
    D_800681C8 = 7;

    func_800539A8();
    func_80050AAC();

    D_80068304 = 1;
}

// https://decomp.me/scratch/oQ837
//INCLUDE_ASM("asm/nonmatchings/update", func_80019C40);
void func_80019C40(void) {
    Vector3D interpolationDelta;
    Vector3D *cameraStartPosition;
    Vector3D *cameraEndPosition;
    char *resource;
    int *counter;
    int count;
    int angleDelta;
    int value;
    int tableOffset;
    int resourceOffset;
    int sourceOffset;
    int resourceSize;
    int baseAddress;

    switch (g_DrawUpdateState.field_04) {
        case 0:
            if (D_80066EEC <= 0) {
                func_8001D658();
            }

            if (g_DrawUpdateState.field_0C == 0) {
                if (g_DrawUpdateState.field_00 == 0) {
                    func_800351D8(0x10);
                }

                func_8002E304();

                if (func_80031B94(&D_8006B2B8.position) < 0x400) {
                    D_8006B2B8.position.x += D_8006B2B8.offset.x;
                    D_8006B2B8.position.y += D_8006B2B8.offset.y;
                }

                g_Spyro.m_0x1E++;

                if (g_Spyro.m_0x1E >= 0x41) {
                    g_Spyro.m_0x1E = 0x40;
                }

                cameraStartPosition = &D_8006B2B8.cameraStart;
                cameraEndPosition = &D_8006B2B8.cameraEnd;

                VecSub(
                    &interpolationDelta,
                    cameraEndPosition,
                    cameraStartPosition
                );

                VecMult(
                    &interpolationDelta,
                    &interpolationDelta,
                    g_DrawUpdateState.field_00
                );

                VecDivide(
                    &interpolationDelta,
                    &interpolationDelta,
                    0x20
                );

                VecAdd(
                    &g_Camera.m_Position,
                    cameraStartPosition,
                    &interpolationDelta
                );

                g_Camera.m_Position.x -=
                    (((Cos(D_8006B2B8.angle) * D_8006B2B8.angleDistance) >> 12)
                    * D_80061BD8[g_DrawUpdateState.field_00 * 4]) >> 12;

                g_Camera.m_Position.y -=
                    (((Sin(D_8006B2B8.angle) * D_8006B2B8.angleDistance) >> 12)
                    * D_80061BD8[g_DrawUpdateState.field_00 * 4]) >> 12;

                value =
                    AngleDifference12Bit(D_8006B2B8.angle, D_8006B2B8.cameraRotationZ)
                    * g_DrawUpdateState.field_00;

                if (value < 0) {
                    value += 0x1F;
                }

                value >>= 5;

                g_Camera.m_Rotation.z =
                    (D_8006B2B8.cameraRotationZ + value) & 0xFFF;

                if (g_DrawUpdateState.field_00 < 0x20) {
                    angleDelta = AngleDifference12Bit(
                        0,
                        g_Camera.m_Rotation.y
                    );

                    angleDelta /= 0x20 - g_DrawUpdateState.field_00;

                    g_Camera.m_Rotation.y =
                        g_Camera.m_Rotation.y + angleDelta;
                } else {
                    g_Camera.m_Rotation.y = 0;
                }
            } else {
                count = g_DrawUpdateState.field_00;

                if (count < 0x1F) {
                    g_DrawUpdateState.field_00 = count + 1;
                    D_80066F68 = (count + 1) << 3;
                }
            }

            counter = &g_DrawUpdateState.field_00;

            if (*counter < 0x20) {
                (*counter)++;
            }

            if (*counter != 0x20) {
                break;
            }

            if (D_80066EEC <= 0) {
                break;
            }

            if (func_80013690() != 0) {
                break;
            }

            func_8004D158(0x1C000);

            baseAddress = D_80069998;

            D_80067170 = 0x16000;
            g_DrawUpdateState.field_04 = 1;
            *counter = 0;
            D_80069A0C = baseAddress + 0x16000;
            break;

        case 1:
        case 2:
        case 3:
            func_titlescreen_and_loading_80071BD4();
            break;

        case 4: {
            int *counter4;
            int transitionResult;

            if (g_DrawUpdateState.field_00 == 0) {
                while (D_80066EEC >= 0) {
                    func_8001D658();
                }

                func_8001B3C8(&D_80067414, 0, 0x248);
                func_8001B3C8(&unsavedData, 0, 0x248);

                if (D_800632AC[D_80066F54] == 0) {
                    func_800171BC();
                } else {
                    func_80030A6C();
                    func_8001C734(D_8006B294);

                    tableOffset = D_80060140[D_80066F54] << 3;

                    resourceOffset =
                        *(int *)((char *)&D_80064DE4 + tableOffset);

                    resourceSize =
                        *(unsigned short *)((char *)&D_80064DEA + tableOffset);

                    sourceOffset =
                        *(unsigned short *)((char *)&D_80064DE8 + tableOffset);

                    resource = (char *)D_80066D44 + resourceOffset;

                    func_80012C1C(
                        resource,
                        resource + sourceOffset,
                        resourceSize
                    );

                    if (D_80066EE4 != 0) {
                        VecCopy(
                            &g_Spyro.m_Position,
                            &D_8006B2B8.position
                        );

                        g_Spyro.m_Vector_0x64.z = D_8006B2B8.field_18;

                        func_800351D8(0x10);
                        func_8001E2E4(&D_80061718);

                        g_Camera.m_UseDirectCameraPosition = 1;
                        g_Camera.m_DisableObjectCollisionChecks = 1;
                        g_Camera.m_0x142 = 0;

                        func_80031B94(&D_8006B2B8.offset);

                        func_8001D87C();
                    }
                }
            }

            counter4 = &g_DrawUpdateState.field_00;
            count = *counter4 + 1;
            *counter4 = count;

            if (count < 9) {
                D_80066F68 = (8 - count) << 5;
            }

            if (D_80066EE4 == 0) {
                break;
            }

            func_8002E304();

            if (*counter4 >= 0xA) {
                transitionResult = func_80031B94(&D_8006B2B8.offset);

                g_Spyro.m_Rotation_0x0C.roll = 0;
                g_Spyro.m_Rotation_0x0C.pitch = 0;

                func_8001D87C();

                if (transitionResult == 0) {
                    func_800351D8(0);

                    D_800681C8 = 3;
                    g_DrawUpdateState.field_04 = 2;
                    *counter4 = 0;
                    g_DrawUpdateState.field_0C = 0;
                    D_80066F68 = 0;
                    D_800670C8 = 1;
                }
            }

            g_Spyro.m_0x1E = 0x20;
            break;
        }

        default:
            break;
    }
}

// https://decomp.me/scratch/ESf4v
//INCLUDE_ASM("asm/nonmatchings/update", func_8001A290);
void func_8001A290(void) {
    g_DrawUpdateState.field_04 = 0;
    g_DrawUpdateState.field_00 = 0;
    D_80066EEC = 0;
    D_80067E04 = 0;
    D_800681C8 = 8;
    D_8006715C = D_80066F90 + 0x10;
    func_80050AAC();
    D_80068304 = 1;
}

// https://decomp.me/scratch/dcuMh
//INCLUDE_ASM("asm/nonmatchings/update", func_8001A2FC);
void func_8001A2FC(void) {
    Vector3D cameraDelta;

    switch (g_DrawUpdateState.field_04) {
        case 0: {
            int *counter;
            int count;

            if (D_80066EEC <= 0) {
                func_8001D658();
            }

            g_Spyro.m_Position.z -= 0x118;
            func_8002E304();

            counter = &g_DrawUpdateState.field_00;
            count = *counter;

            if (count < 0x10) {
                *counter = count + 1;
                D_80066F68 = (count + 1) << 3;
                break;
            }

            func_8004C484();

            D_80069941 = 0;
            D_80069942 = 0;
            D_80069943 = 0;
            D_800699B5 = 0;
            D_800699B6 = 0;
            D_800699B7 = 0;

            func_8004D158(0x1C000);

            while (D_80066EEC < 2) {
                func_8001D658();
            }

            if (D_80066F54 == 0) {
                if (D_8006B08C == 0) {
                    func_80019230(6);
                    break;
                }
            }

            if (D_80066F54 == 9) {
                if (D_8006B098 == 0) {
                    func_80019230(10);
                    break;
                }
            }

            g_DrawUpdateState.field_04 = 1;
            g_DrawUpdateState.field_00 = 0;
            D_800670C8 = 1;
            break;
        }

        case 1:
        case 2:
            func_titlescreen_and_loading_80072F9C();
            break;

        case 3:
            while (D_80066EEC >= 0) {
                func_8001D658();
            }

            D_800670C8 = 1;
            g_DrawUpdateState.field_04 = 4;
            g_DrawUpdateState.field_00 = 0;
            break;

        case 4: {
            /* State counter */
            int *counter;
            int count;
            int nextCount;

            /* Spyro initialisation and camera */
            int positionZ;
            int initAngle;
            int angle;

            /* Resource lookup */
            int tableOffset;
            int resourceOffset;
            int sourceOffset;
            int resourceSize;

            /* Pointers */
            unsigned char *anglePtr;
            char *resource;
            
            counter = &g_DrawUpdateState.field_00;
            count = *counter;
            nextCount = count + 1;

            if (count == 0) {
                func_8001B3C8(&D_80067414, 0, 0x248);
                func_8001B3C8(&unsavedData, 0, 0x248);

                func_80030A6C();
                func_8001C734(D_8006B294);

                anglePtr = &g_Spyro.m_Rotation_0x0C.yaw;

                initAngle = g_Spyro.m_Vector_0x64.z;
                positionZ = g_Spyro.m_Position.z;

                initAngle >>= 4;
                positionZ -= 0x164;

                *anglePtr = initAngle;
                g_Spyro.m_Position.z = positionZ;

                func_8004C0C8(
                    &D_80067414,
                    &g_Spyro.m_Position,
                    initAngle & 0xFF,
                    anglePtr
                );

                g_Spyro.m_Position.z += 0x164;

                func_800351D8(6);

                g_Spyro.m_Position.z += 0x3000;

                tableOffset = D_80060140[D_80066F54] << 3;

                resourceOffset =
                    *(int *)((char *)&D_80064DE4 + tableOffset);

                resourceSize =
                    *(unsigned short *)((char *)&D_80064DEA + tableOffset);

                sourceOffset =
                    *(unsigned short *)((char *)&D_80064DE8 + tableOffset);

                resource = (char *)D_80066D44 + resourceOffset;

                func_80012C1C(
                    resource,
                    resource + sourceOffset,
                    resourceSize
                );

                count = *counter;
                nextCount = count + 1;
            }

            *counter = nextCount;
            
            if (nextCount < 9) {
                D_80066F68 = (8 - nextCount) << 5;
            }

            g_Spyro.m_0x20C = 0x10000002;
            func_8002A07C();

            VecSub(
                &cameraDelta,
                &g_Spyro.m_Position,
                &g_Camera.m_Position
            );

            g_Camera.m_Rotation.x = 0;

            angle = VecMagnitude(&cameraDelta, 0);

            g_Camera.m_Rotation.y =
                -Atan2(angle, cameraDelta.z, 1);

            g_Camera.m_Rotation.z =
                Atan2(cameraDelta.x, cameraDelta.y, 1);

            angle = func_8003EE84(&g_Spyro.m_Position, 0x4000);

            if (g_Spyro.m_Position.z - angle < 0x1A4) {
                D_800681C8 = 0;
            }

            break;
        }

        default:
            break;
    }
}

// https://decomp.me/scratch/bUmyL
//INCLUDE_ASM("asm/nonmatchings/update", func_8001A6F8);
void func_8001A6F8(void) {
    D_800681C8 = 9;
    g_DrawUpdateState.field_04 = 0;
    D_80066F68 = 0;
    if ((D_80066F90 != 0xB) || (D_8006B084[0] != 0)) {
        D_8006715C = D_80064B84[D_80066F54];
    } else {
        D_8006715C = D_80066F90;
    }
    D_80066EEC = 0;
    func_80050AAC();
    D_80068304 = 1;
}

// https://decomp.me/scratch/oqgAl
//INCLUDE_ASM("asm/nonmatchings/update", func_8001A79C);
void func_8001A79C(void) {
    int state = g_DrawUpdateState.field_04;

    switch (state) {
        case 0:
            if (D_80066EEC < 2) {
                func_8001D658();
            }

            D_80066F68 += 0x10;

            if (D_80066F68 >= 0x100) {
                func_8004C484();
                func_8004D158(0x1C000);

                while (D_80066EEC < 2) {
                    func_8001D658();
                }

                if (D_8006712C >= 0) {
                    func_titlescreen_and_loading_80077374(0);
                    func_8001AAA4();
                } else {
                    g_DrawUpdateState.field_04 = 1;
                    g_DrawUpdateState.field_00 = 0;
                    D_800670C8 = 1;
                    D_80066F90 = D_8006715C;
                    D_80066FD0 = D_80066F54;
                }
            }
            break;

        case 1:
        case 2:
            func_titlescreen_and_loading_80073510();
            break;

        case 3:
            while (D_80066EEC >= 0) {
                func_8001D658();
            }

            func_800171BC();
            break;

        default:
            break;
    }
}

// https://decomp.me/scratch/DZuSH
//INCLUDE_ASM("asm/nonmatchings/update", func_8001A910);

void func_8001A910(void) {
    D_800681C8 = 0xA;
    D_800670EC = 0;
    D_800670E8 = 0;
    D_80066F0C = 0;
    D_80066EE8 = -1;
    D_80067080 = 0;
    D_80067184 = 0;
    D_80067128 = 0;
    D_8006707C = 0;
    D_80066F34 = 0;
    func_80013810(D_800682D8, D_80011110, wadHeader.unk2.size, wadHeader.unk2.offset);
    func_80050AAC();
}

// https://decomp.me/scratch/f7Bd3
//INCLUDE_ASM("asm/nonmatchings/update", func_8001A9B0);

void func_8001A9B0(void) {
    int temp_v1;

    switch (D_80066EE8) {                           /* irregular */
        case 0x63:
            D_80066EEC = 1;
            if (D_80067048 != -1) {
                func_80019230(0);
                temp_v1 = D_80067048;
                D_80067048 = -1;
                D_80066EEC = 0;
                D_80066F90 = temp_v1;
            } else {
                func_80019230(0x10);
            }
            D_80067128 = 0;
            D_80066EE8 = D_80066EE8 + 1;
            return;
        case 0x64:
            D_80067128 += D_80067018;
            func_8001D658();
            return;
        default:
            func_credits_8006D96C();
            return;
    }
}

// https://decomp.me/scratch/4drl9
//INCLUDE_ASM("asm/nonmatchings/update", func_8001AAA4);
void func_8001AAA4(void) {
    int *sparxPtr;
    unsigned char *savedFlagPtr;
    unsigned char savedFlag;

    D_800681C8 = 0xB;

    D_80067024 = 0;
    D_80067178 = 0;
    D_80067044 = 0;
    D_80067100 = 0;
    D_8006701C = 0;

    func_8004D158(0x1C000);

    // Clear the main game-state structures.
    func_8001B3C8(&D_80067E00, 0, 0x84);
    func_8001B3C8(&D_8006765C, 0, 0x7C);
    func_8001B3C8(&g_Spyro, 0, 0x2C4);
    func_8001B3C8(&D_800698D0, 0, 0x1C);
    func_8001B3C8(&D_8006AA1C, 0, 0x130);
    func_8001B3C8(&g_Camera, 0, 0x1F4);

    // Preserve the current Sparx hitpoint value.
    sparxPtr = &D_80061A8C;

    g_Spyro.m_0x264 = -1;
    g_Spyro.m_0x26C = -1;
    g_Spyro.m_Timer = *sparxPtr;

    func_8001B3C8(&D_80067414, 0, 0x248);
    func_8001B3C8(&unsavedData, 0, 0x248);

    // Preserve the superflame flag while clearing the surrounding state.
    savedFlagPtr = &D_800698BB;
    savedFlag = *savedFlagPtr;

    func_8001B3C8((savedFlagPtr - 3), 0, 0x18);

    *savedFlagPtr = savedFlag;

    // Restore the default Sparx structure.
    func_8001B40C(sparxPtr, (int *)&D_80061AB4, 0x28);

    func_80059D5C(func_8001C2D8());
}

// https://decomp.me/scratch/IrXxG
//INCLUDE_ASM("asm/nonmatchings/update", func_8001AC20);
void func_8001AC20(void) {
    func_titlescreen_and_loading_80079DF0();
}

// https://decomp.me/scratch/7z0r9
INCLUDE_ASM("asm/nonmatchings/update", func_8001AC40);

INCLUDE_ASM("asm/nonmatchings/update", func_8001AF18);

// https://decomp.me/scratch/yUF5A - 100%
//INCLUDE_ASM("asm/nonmatchings/update", func_8001B050);

void func_8001B050(enum UpdateFlags arg0) { // update from flags

    if (arg0 & UPDATE_ENV) {
        func_800225F8(D_80067018);
        func_80023778();
        func_80023994();
        func_80023A9C();
    }
    if (arg0 & UPDATE_MOBYS) {
        if (D_800670F0 != nullptr) {
            D_800670F0();
        }
    }
    if (arg0 & UPDATE_SPYRO) {
        func_8002A07C();
    }
    if (arg0 & UPDATE_PARTS) {
        if (D_800670F8 != nullptr) {
            D_800670F8(D_80067018);
        }
        func_800504A8();
    }
    if (arg0 & UPDATE_CAMERA) {
        func_8001D87C();
    }
    if (arg0 & UPDATE_HUD) {
        func_80051D94();
    }

}

// https://decomp.me/scratch/uE60Z - 100%
//INCLUDE_ASM("asm/nonmatchings/update", func_8001B140);
void func_8001B140(void) {
    D_800670C8 = 0;
    func_8001271C();
    func_80012CBC();
    switch (D_800681C8) {
        case 0:
            func_800159C8();
            break;
        case 1:
            func_80016328();
            break;
        case 2:
            if (g_Camera.m_CameraSubstate == 2) {
                D_80066F84();
                func_8001B050(0x11);
            } else {
                func_8001B050(0x10);
            }
            break;
        case 3:
            func_8001722C();
            break;
        case 4:
            func_800176A4();
            break;
        case 5:
            func_80019364();
            break;
        case 6:
            func_titlescreen_and_loading_800742F8();
            break;
        case 7:
            func_80019C40();
            break;
        case 8:
            func_8001A2FC();
            break;
        case 9:
            func_8001A79C();
            break;
        case 10:
            func_8001A9B0();
            break;
        case 11:
            func_8001AC20();
            break;
        case 12:
            func_8001AF18();
            break;
    }
    func_80050D38();
}
