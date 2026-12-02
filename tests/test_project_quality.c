#include "project_quality.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static pl_project_quality_profile_v1 valid_profile(void) {
    static const pl_formula_contract_v1 formula = {
        "processor.frequency.v1", "MHz", PL_FORMULA_BINARY64,
        PL_ROUND_NEAREST_EVEN, 1e-12, 1e-10, 1
    };
    const pl_project_quality_profile_v1 profile = {
        "processor-systems", 2u, 1u,
        PL_QUALITY_AUDIENCE_OPERATOR, PL_QUALITY_TONE_RESPECTFUL,
        PL_QUALITY_URGENCY_INFORMATIONAL, 1, 1,
        "Pytyliki", "pytyliki", "Read-only processor discovery and bounded measurements.",
        1u, 1u, PL_RECOGNITION_UNMEASURED, 0u, NULL, 0u, 0.0,
        &formula, 1u
    };
    return profile;
}

static void test_catalogue(void) {
    assert(pl_quality_concept_count() == PL_QUALITY_CONCEPT_COUNT);
    assert(pl_quality_concept_validate());
    for (size_t i = 0; i < PL_QUALITY_CONCEPT_COUNT; ++i) {
        const pl_quality_concept_v1 *concept = pl_quality_concept_at(i);
        assert(concept != NULL);
        assert(concept->alias_count == PL_QUALITY_ALIASES_PER_CONCEPT);
        assert(pl_quality_concept_find(concept->id) == concept);
    }
    assert(pl_quality_concept_at(PL_QUALITY_CONCEPT_COUNT) == NULL);
    const pl_quality_concept_v1 *matches[2] = { NULL, NULL };
    assert(pl_quality_alias_lookup("Дипломатичность", matches, 2u) == 1u);
    assert(strcmp(matches[0]->id, "tactfulness") == 0);
    assert(pl_quality_alias_lookup("неизвестный термин", matches, 2u) == 0u);
    assert(pl_quality_alias_lookup(NULL, matches, 2u) == 0u);
}

static void test_profile_contract(void) {
    pl_project_quality_profile_v1 profile = valid_profile();
    assert(pl_quality_profile_validate(&profile) == PL_QUALITY_OK);
    profile.scope_count = 0u;
    assert(pl_quality_profile_validate(&profile) == PL_QUALITY_INVALID_SPECIALIZATION);
    profile = valid_profile();
    profile.consent_required = 0;
    assert(pl_quality_profile_validate(&profile) == PL_QUALITY_INVALID_INTERACTION);
    profile = valid_profile();
    profile.claim_evidence_count = 0u;
    assert(pl_quality_profile_validate(&profile) == PL_QUALITY_UNSUPPORTED_MARKETING_CLAIM);
    profile = valid_profile();
    profile.name_slug = "Pytyliki";
    assert(pl_quality_profile_validate(&profile) == PL_QUALITY_INVALID_NAME);
}

static void test_formula_contract(void) {
    pl_formula_contract_v1 formula = {
        "processor.frequency.v1", "MHz", PL_FORMULA_BINARY64,
        PL_ROUND_NEAREST_EVEN, 1e-12, 1e-10, 1
    };
    double error = -1.0;
    assert(pl_quality_formula_matches(&formula, 3.2, 3.2 + 1e-11, &error));
    assert(error > 0.0 && error < 1e-10);
    assert(!pl_quality_formula_matches(&formula, NAN, 3.2, NULL));
    assert(!pl_quality_formula_matches(&formula, INFINITY, 3.2, NULL));
    formula.absolute_tolerance = -1.0;
    assert(!pl_quality_formula_matches(&formula, 3.2, 3.2, NULL));
}

static void test_recognition_contract(void) {
    pl_project_quality_profile_v1 profile = valid_profile();
    profile.recognition = PL_RECOGNITION_MEASURED;
    profile.recognition_sample_count = 64u;
    profile.recognition_source_id = "field-study-2026-q4";
    profile.recognition_window_days = 14u;
    profile.recognition_rate = 0.25;
    assert(pl_quality_profile_validate(&profile) == PL_QUALITY_OK);
    profile.recognition_source_id = NULL;
    assert(pl_quality_profile_validate(&profile) == PL_QUALITY_INVALID_RECOGNITION);
    profile = valid_profile();
    profile.recognition_sample_count = 8u;
    assert(pl_quality_profile_validate(&profile) == PL_QUALITY_INVALID_RECOGNITION);
}

int main(void) {
    test_catalogue();
    test_profile_contract();
    test_formula_contract();
    test_recognition_contract();
    puts("Pytyliki project quality v1 tests: PASS");
    return 0;
}
