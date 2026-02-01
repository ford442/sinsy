# English Singing Support - Evaluation & Implementation Plan

## Current Status Evaluation
The current Sinsy implementation for English support is in a "skeleton" state. The necessary infrastructure exists, but critical logic and data are missing.

### Working Components
- **Architecture**: `ConfManager` correctly switches between Japanese and English based on the language flag.
- **Voice Support**: `cmu_us_arctic_slt.htsvoice` (English female voice) is available.
- **Web Demo**: The web interface supports selecting voices and songs.

### Critical Gaps
1.  **Phoneme Classification (High Priority)**:
    - `GeneralConf.cpp` currently marks **all phonemes as CONSONANTS**.
    - It ignores the `english.utf_8.conf` file which defines vowels.
    - **Impact**: Sinsy cannot correctly assign duration or pitch to syllables because it doesn't know which part of the syllable is the vowel (the sustain part). This results in broken or garbled synthesis.

2.  **Dictionary Size (High Priority)**:
    - `english.utf_8.table` contains only ~20 words.
    - **Impact**: Any song with words outside this tiny set will fail or fallback to silence/error.

3.  **Missing File Loading**:
    - `index.html` does not load `english.macron`.
    - `GeneralConf.cpp` does not read the `conf` or `macron` files provided to it.

## Implementation Plan

### Step 1: Fix Phoneme Classification
**Target**: `lib/converter/GeneralConf.cpp`, `lib/converter/GeneralConf.h`
- Modify `GeneralConf::read` to:
    - Parse the `conf` file (e.g., `english.utf_8.conf`).
    - Extract the `VOWELS` list.
    - Store vowels in a `std::set` for fast lookup.
- Update the loop that parses `english.utf_8.table`:
    - Check each phoneme against the loaded vowels list.
    - Assign `PhonemeInfo::TYPE_VOWEL` if it matches, otherwise `PhonemeInfo::TYPE_CONSONANT`.

### Step 2: Expand English Dictionary
**Target**: `dic/english.utf_8.table`
- Expand the current dictionary with a larger set of words (e.g., from CMU Dict).
- Ensure the format matches Sinsy's expectation: `WORD p1 p2 p3 ...`.

### Step 3: Update Web Loader
**Target**: `index.html`
- Add `english.macron` to the `dicFiles` array in the JavaScript code to ensure all config files are available in the Emscripten filesystem.

### Step 4: Verification
- Synthesize a simple English song (e.g., "Twinkle Twinkle Little Star") using the updated code.
- Verify that vowels are sustained and pitch changes are audible.
