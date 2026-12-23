#include "render/ModelParts.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include <NiAlphaProperty.h>
#include <NiGeometry.h>
#include <NiLight.h>
#include <NiNode.h>
#include <NiPointLight.h>
#include <NiShaderFactory.h>
#include <NiSourceTexture.h>
#include <NiTexturingProperty.h>
#include <NiTimeController.h>
#include <NiTriStrips.h>

#include "game/GameGlobals.h"
#include "render/HudDraw.h"
#include "render/Renderer.h"
#include "render/ShaderChoice.h"
#include "render/WaterSparkle.h"

// The primes GetHashSize picks from; the last is only returned, never compared.
static const int s_hashSizes[] = {
    3,   5,   7,   11,  13,  17,  19,  23,  29,  31,  37,  41,  43,  47,  53,  59,  61,  67,
    71,  73,  79,  83,  89,  97,  101, 103, 107, 109, 113, 127, 131, 137, 139, 149, 151, 157,
    163, 167, 173, 179, 181, 191, 193, 197, 199, 211, 223, 227, 229, 233, 239, 241, 251, 257,
};
static const unsigned int s_hashSizeCount = sizeof(s_hashSizes) / sizeof(s_hashSizes[0]);

unsigned int GetHashSize(unsigned int count) {
    unsigned int i = 0;
    do {
        if (s_hashSizes[i] > (int)count) {
            break;
        }
        i++;
    } while (i < s_hashSizeCount - 1);
    return s_hashSizes[i];
}

bool MatchName(const char* name, const char* pattern) {
    if (name == NULL || *name == '\0') {
        return false;
    }
    if (pattern == NULL || *pattern == '\0') {
        return true;
    }
    const char* slash = strrchr(name, '/');
    const char* backslash = strrchr(name, '\\');
    if (slash < backslash) {
        slash = backslash;
    }
    const char* file = slash != NULL ? slash + 1 : name;
    const char* star = strchr(pattern, '*');
    if (star == NULL) {
        return _stricmp(file, pattern) == 0;
    }
    if (_strnicmp(file, pattern, star - pattern) != 0) {
        return false;
    }
    if (star[1] == '\0') {
        return true;
    }
#ifdef PIRATES_BUGFIX
    // A name shorter than the suffix would have the suffix compared from before the start of the name.
    if (strlen(file) < strlen(star + 1)) {
        return false;
    }
#endif
    return _stricmp(file + strlen(file) - (strlen(pattern) - (star - pattern) - 1), star + 1) == 0;
}

NiTexturingProperty* FindBaseTextureProperty(NiAVObject* object, const char* pattern) {
    NiTexturingProperty* property = (NiTexturingProperty*)object->GetProperty(NiProperty::TEXTURING);
    if (property != NULL) {
        NiSourceTexture* source = NiDynamicCast(NiSourceTexture, property->GetBaseTexture());
        if (source != NULL && MatchName(source->GetFilename(), pattern)) {
            return property;
        }
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                NiTexturingProperty* found = FindBaseTextureProperty(child, pattern);
                if (found != NULL) {
                    return found;
                }
            }
        }
    }
    return NULL;
}

NiTexturingProperty* FindDecalTextureProperty(NiAVObject* object, const char* pattern) {
    NiTexturingProperty* property = (NiTexturingProperty*)object->GetProperty(NiProperty::TEXTURING);
    if (property != NULL && property->GetDecalMapCount() != 0) {
        NiSourceTexture* source = NiDynamicCast(NiSourceTexture, property->GetDecalMap(0)->GetTexture());
        if (source != NULL && MatchName(source->GetFilename(), pattern)) {
            return property;
        }
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                NiTexturingProperty* found = FindDecalTextureProperty(child, pattern);
                if (found != NULL) {
                    return found;
                }
            }
        }
    }
    return NULL;
}

NiAVObject* FindObject(NiAVObject* object, const char* name, const char* texture) {
    if (MatchName(object->GetName(), name)) {
        if (texture == NULL) {
            return object;
        }
        NiTexturingProperty* property = (NiTexturingProperty*)object->GetProperty(NiProperty::TEXTURING);
        if (property != NULL) {
            NiSourceTexture* source = NiDynamicCast(NiSourceTexture, property->GetBaseTexture());
            if (source != NULL && MatchName(source->GetFilename(), texture)) {
                return object;
            }
        }
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                NiAVObject* found = FindObject(child, name, texture);
                if (found != NULL) {
                    return found;
                }
            }
        }
    }
    return NULL;
}

void ReplaceTexture(NiAVObject* object, const char* name, const char* oldTexture, const char* newTexture) {
    NiTexturingProperty* property = (NiTexturingProperty*)object->GetProperty(NiProperty::TEXTURING);
    if (property != NULL && MatchName(object->GetName(), name)) {
        NiSourceTexture* source = NiDynamicCast(NiSourceTexture, property->GetBaseTexture());
        if (source != NULL && MatchName(source->GetFilename(), oldTexture) &&
            !MatchName(source->GetFilename(), newTexture)) {
            property->SetBaseTexture(LoadTexture(newTexture, NULL));
        }
        NiTexturingProperty::ShaderMap* map = property->GetShaderMap(2);
        if (map != NULL) {
            source = NiDynamicCast(NiSourceTexture, map->GetTexture());
            if (source != NULL && MatchName(source->GetFilename(), oldTexture) &&
                !MatchName(source->GetFilename(), newTexture)) {
                map->SetTexture(LoadTexture(newTexture, NULL));
            }
        }
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                ReplaceTexture(child, name, oldTexture, newTexture);
            }
        }
    }
}

void SetPennantRotation(NiAVObject* object, const NiMatrix3& rotation) {
    if (MatchName(object->GetName(), "Dummy_pennant")) {
        object->SetRotate(rotation);
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                SetPennantRotation(child, rotation);
            }
        }
    }
}

void SetFlagPivotRotation(NiAVObject* object, const NiMatrix3& rotation) {
    if (MatchName(object->GetName(), "bone_flag_*_pivot")) {
        object->SetRotate(rotation);
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                SetFlagPivotRotation(child, rotation);
            }
        }
    }
}

void SetFlagNodeTexture(NiAVObject* object, const char* code, int variant) {
    NiTexturingProperty* property = FindBaseTextureProperty(object, "flag_*");
    if (property == NULL) {
        return;
    }
    NiSourceTexture* source = NiDynamicCast(NiSourceTexture, property->GetBaseTexture());
    if (source == NULL) {
        return;
    }
    const char* current = source->GetFilename();
    char name[260];
    strcpy(name, current);
    char* p = strrchr(name, '_');
    if (p != NULL) {
        p[1] = '\0';
    }
    strcat(name, code);
    if (variant != -1) {
        p = strchr(name, '\0');
        p[0] = (char)('0' + variant);
        p[1] = '\0';
    }
    strcat(name, ".dds");
    if (!MatchName(name, current)) {
        property->SetBaseTexture(LoadTexture(name, NULL));
    }
}

void SetNationTexture(NiAVObject* object, const char* pattern, const char* code) {
    NiTexturingProperty* property = FindBaseTextureProperty(object, pattern);
    if (property == NULL) {
        return;
    }
    NiSourceTexture* source = NiDynamicCast(NiSourceTexture, property->GetBaseTexture());
    if (source == NULL) {
        return;
    }
    const char* current = source->GetFilename();
    char name[260];
    strcpy(name, current);
    char* p = strrchr(name, '_');
    if (p != NULL) {
        p[1] = '\0';
    }
    strcat(name, code);
    strcat(name, ".dds");
    if (!MatchName(name, current)) {
        property->SetBaseTexture(LoadTexture(name, NULL));
    }
}

void SetDecalNationTexture(NiAVObject* object, const char* pattern, const char* code) {
    NiTexturingProperty* property = FindDecalTextureProperty(object, pattern);
    if (property == NULL) {
        return;
    }
    NiTexturingProperty::Map* decal = property->GetDecalMap(0);
    NiSourceTexture* source = NiDynamicCast(NiSourceTexture, decal->GetTexture());
    if (source == NULL) {
        return;
    }
    const char* current = source->GetFilename();
    char name[260];
    strcpy(name, current);
    char* p = strrchr(name, '_');
    if (p != NULL) {
        p[1] = '\0';
    }
    strcat(name, code);
    strcat(name, ".dds");
    if (!MatchName(name, current)) {
        decal->SetTexture(LoadTexture(name, NULL));
    }
}

void ShowRopeGeometry(NiAVObject* object, bool show) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        NiTexturingProperty* property = (NiTexturingProperty*)object->GetProperty(NiProperty::TEXTURING);
        if (property == NULL) {
            return;
        }
        NiSourceTexture* source = NiDynamicCast(NiSourceTexture, property->GetBaseTexture());
        if (source == NULL || !MatchName(source->GetFilename(), "ship_rope*")) {
            return;
        }
        object->SetAppCulled(!show);
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                ShowRopeGeometry(child, show);
            }
        }
    }
}

void SetSailShape(NiAVObject* object, float spread, float turn) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        if (!MatchName(object->GetName(), "saill*")) {
            return;
        }
        if (turn != 0.0f && fabs(object->GetTranslate().x) >= 100.0f) {
            return;
        }
        NiMatrix3 rotation;
        rotation.MakeZRotation(turn);
        rotation.SetEntry(1, 1, rotation.GetEntry(1, 1) * spread);
        rotation.SetEntry(2, 2, rotation.GetEntry(2, 2) * spread);
        object->SetRotate(rotation);
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                SetSailShape(child, spread, turn);
            }
        }
    }
}

void SetSailDamageMaps(NiGeometry* sail, unsigned int step) {
    NiTexturingProperty* property = (NiTexturingProperty*)sail->GetProperty(NiProperty::TEXTURING);
    if (step == 0) {
        property->SetShaderMap(0, NULL);
        property->SetShaderMap(1, NULL);
        property->SetShaderMap(2, NULL);
        property->SetShaderMap(3, NULL);
        NiShaderFactory::DetachShader(sail);
        return;
    }
    NiTexturingProperty::ShaderMap* current = property->GetShaderMap(0);
    if (current == NULL || current->GetID() != step) {
        NiTexturingProperty::Map* base = property->GetBaseMap();
        NiTexturingProperty::ShaderMap* baseMap = new NiTexturingProperty::ShaderMap(
            base->GetTexture(), 0, base->GetClampMode(), base->GetFilterMode(), step);
        NiTexturingProperty::ShaderMap* emblemMap;
        if (property->GetDecalMapCount() == 0) {
            NiTexture* blank = LoadTexture("ship_sail_emblem_sml_blank.dds", NULL);
            emblemMap = new NiTexturingProperty::ShaderMap(blank, 0, NiTexturingProperty::WRAP_S_WRAP_T,
                                                           NiTexturingProperty::FILTER_BILERP, 0);
        } else {
            NiTexturingProperty::Map* decal = property->GetDecalMap(0);
            emblemMap = new NiTexturingProperty::ShaderMap(decal->GetTexture(), 1, NiTexturingProperty::CLAMP_S_CLAMP_T,
                                                           decal->GetFilterMode(), 0);
        }
        char name[256];
        sprintf(name, "ship_sail_damage%03d.dds", step * 20);
        NiTexture* texture = LoadTexture(name, NULL);
        NiTexturingProperty::ShaderMap* damageMap = new NiTexturingProperty::ShaderMap(
            texture, 0, NiTexturingProperty::WRAP_S_WRAP_T, NiTexturingProperty::FILTER_BILERP, 0);
        sprintf(name, "ship_sail_scorch%03d.dds", step * 20);
        texture = LoadTexture(name, NULL);
        NiTexturingProperty::ShaderMap* scorchMap = new NiTexturingProperty::ShaderMap(
            texture, 0, NiTexturingProperty::WRAP_S_WRAP_T, NiTexturingProperty::FILTER_BILERP, 0);
        property->SetShaderMap(0, baseMap);
        property->SetShaderMap(1, emblemMap);
        property->SetShaderMap(2, damageMap);
        property->SetShaderMap(3, scorchMap);
    }
    g_shaderChoices[SHADER_CHOICE_SAIL]->Attach(sail, 0xffffffff);
}

void AttachHullShader(NiAVObject* object, bool playerColour) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = NiDynamicCast(NiNode, object);
        NiTexturingProperty* property = (NiTexturingProperty*)node->GetProperty(NiProperty::TEXTURING);
        if (property != NULL) {
            NiTexture* texture = property->GetBaseTexture();
            if (texture != NULL && NiIsKindOf(NiSourceTexture, texture) &&
                MatchName(((NiSourceTexture*)texture)->GetFilename(), "ship_playercolor_*")) {
                playerColour = true;
            }
        }
        for (int i = 0; i < (int)node->GetArrayCount(); i++) {
            AttachHullShader(node->GetAt(i), playerColour);
        }
        return;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        // The result is not used.
        _stricmp(object->GetName(), "hull:0");
        if (playerColour || FindBaseTextureProperty(object, "ship_playercolor_*") != NULL) {
            g_shaderChoices[SHADER_CHOICE_SHIP_HULL]->Attach((NiGeometry*)object, 0xffffffff);
        }
    }
}

void ShowSailDamage(NiAVObject* object, int damage) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        NiTexturingProperty* property = (NiTexturingProperty*)object->GetProperty(NiProperty::TEXTURING);
        if (property == NULL) {
            return;
        }
        NiSourceTexture* source = NiDynamicCast(NiSourceTexture, property->GetBaseTexture());
        if (source == NULL) {
            return;
        }
        const char* file = source->GetFilename();
        if (!MatchName(file, "ship_sail_*")) {
            return;
        }
        int kind = 0;
        const char* sail = strstr(file, "ship_sail_") + 10;
        if (_strnicmp(sail, "main", 4) == 0) {
            kind = 0;
        }
        if (_strnicmp(sail, "top", 3) == 0) {
            kind = 1;
        }
        if (_strnicmp(sail, "gaff", 4) == 0) {
            kind = 2;
        }
        if (_strnicmp(sail, "stay", 4) == 0) {
            kind = 3;
        }
        SetSailDamageMaps((NiGeometry*)object, (damage / 5 + kind) / 4);
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                ShowSailDamage(child, damage);
            }
        }
    }
}

void ShowHullDamage(int step, NiAVObject* object, bool hullShader) {
    NiTexturingProperty* property = FindBaseTextureProperty(object, "ship_playercolor_*");
    if (property == NULL) {
        return;
    }
    char name[64];
    sprintf(name, "ship_hull_damage%03d.dds", step * 20);
    NiTexture* texture = LoadTexture(name, NULL);
    if (texture == NULL) {
        return;
    }
    if (property->GetDecalMapCount() > 1 && property->GetDecalMap(1) != NULL) {
        property->GetDecalMap(1)->SetTexture(texture);
        property->GetDecalMap(1)->SetTextureIndex(1);
    } else {
        property->SetDecalMap(1, new NiTexturingProperty::Map(texture, 1, NiTexturingProperty::WRAP_S_WRAP_T,
                                                              NiTexturingProperty::FILTER_BILERP, NULL));
    }
    if (hullShader) {
        AttachHullShader(object, false);
    }
}

void SetQuadColours(NiAVObject* object, unsigned int colour0, unsigned int colour1, unsigned int colour2,
                    unsigned int colour3) {
    if (!NiIsKindOf(NiTriStrips, object)) {
        return;
    }
    NiGeometryData* data = ((NiTriStrips*)object)->GetModelData();
    NiColorA* colours = data->GetColors();
    colours[1] = ArgbToColor(colour0);
    colours[0] = ArgbToColor(colour1);
    colours[2] = ArgbToColor(colour2);
    colours[3] = ArgbToColor(colour3);
    data->MarkAsChanged(NiGeometryData::COLOR_MASK);
}

float GetAnimationLength(NiObjectNET* object) {
    if (object == NULL) {
        return 0.0f;
    }
    float length = 0.0f;
    for (NiTimeController* controller = object->GetControllers(); controller != NULL;
         controller = controller->GetNext()) {
        if (length <= controller->GetEndKeyTime()) {
            length = controller->GetEndKeyTime();
        }
    }
    if (NiIsKindOf(NiAVObject, object)) {
        for (int type = 0; type < NiProperty::MAX_TYPES; type++) {
            NiProperty* property = ((NiAVObject*)object)->GetProperty(type);
            if (property != NULL) {
                float propertyLength = GetAnimationLength(property);
                if (length <= propertyLength) {
                    length = propertyLength;
                }
            }
        }
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                float childLength = GetAnimationLength(child);
                if (length <= childLength) {
                    length = childLength;
                }
            }
        }
    }
    return length;
}

void CopyGeometryData(NiAVObject* object) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiGeometry, object)) {
        NiGeometry* geometry = (NiGeometry*)object;
        NiObjectPtr spCopy = geometry->GetModelData()->CreateDeepCopy();
        geometry->SetModelData((NiGeometryData*)(NiObject*)spCopy);
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            NiAVObject* child = node->GetAt(i);
            if (child != NULL) {
                CopyGeometryData(child);
            }
        }
    }
}

void SetLightsAffectedNode(NiAVObject* object, NiNode* node, float scale) {
    if (object == NULL) {
        return;
    }
    if (NiIsKindOf(NiLight, object)) {
        NiLight* light = (NiLight*)object;
        light->DetachAllAffectedNodes();
        if (NiIsKindOf(NiPointLight, light)) {
            NiPointLight* point = (NiPointLight*)light;
            float inverse = 1.0f / scale;
            point->SetConstantAttenuation(point->GetConstantAttenuation() * point->GetScale() * inverse);
            point->SetLinearAttenuation(point->GetLinearAttenuation() * point->GetScale() * inverse);
            point->SetQuadraticAttenuation(point->GetQuadraticAttenuation() * point->GetScale() * inverse);
            point->SetScale((float)fabs(scale));
        }
        if (node != NULL) {
            light->AttachAffectedNode(node);
        }
        g_bUpdateEffects = 1;
        return;
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* parent = (NiNode*)object;
        for (unsigned int i = 0; i < parent->GetArrayCount(); i++) {
            NiAVObject* child = parent->GetAt(i);
            if (child != NULL) {
                SetLightsAffectedNode(child, node, scale);
            }
        }
    }
}

void SetEmittanceRecursive(NiAVObject* object, const NiColor* color) {
    if (object == NULL) {
        return;
    }
    SetEmittance(object, color);
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            SetEmittanceRecursive(node->GetAt(i), color);
        }
    }
}

void SetAlphaTestReference(NiAVObject* object, unsigned char reference) {
    if (object == NULL) {
        return;
    }
    NiAlphaProperty* alpha = (NiAlphaProperty*)object->GetProperty(NiProperty::ALPHA);
    if (alpha != NULL && alpha->GetNoSorter()) {
        alpha->SetTestRef(reference);
        alpha->SetAlphaTesting(true);
        alpha->SetTestMode(NiAlphaProperty::TEST_GREATER);
    }
    if (NiIsKindOf(NiNode, object)) {
        NiNode* node = (NiNode*)object;
        for (unsigned int i = 0; i < node->GetArrayCount(); i++) {
            SetAlphaTestReference(node->GetAt(i), reference);
        }
    }
}
