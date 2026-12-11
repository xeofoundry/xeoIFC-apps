/* Load an IFC file with the xeoifc library, find the external walls and write them to a new IFC file.
 * The same flow as ../python/external_walls.py and ../csharp/Program.cs: all three print the same lines.
 *
 *   external_walls <model.ifc>
 *
 * The library sits next to the executable (CMakeLists.txt copies it there). With XEO_IFC_LICENSE_KEY set, the written
 * file is plain; without a key it carries the "xeoIFC evaluation version" marker. The program uses the functions
 * without JSON of ABI level 2 (XEOIFC_ABI_VERSION): ids, text and numbers in and out. */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <xeoifc.h>

#ifdef _WIN32
#include <windows.h>
static char* full_path(const wchar_t* path, char* out, size_t size) {
    wchar_t resolved[4096];
    if (!_wfullpath(resolved, path, sizeof resolved / sizeof *resolved)) return NULL;
    return WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, resolved, -1, out, (int)size, NULL, NULL) ? out : NULL;
}
#else
#include <limits.h>
static char* full_path(const char* path, char* out, size_t size) {
    char resolved[PATH_MAX];
    if (!realpath(path, resolved) || strlen(resolved) >= size) return NULL;
    return strcpy(out, resolved);
}
#endif

/* The number after "key": in the load statistics, which the library writes as compact JSON. Use a real JSON parser in
 * production code. */
static double number_of(const char* json, const char* key) {
    char pattern[128];
    snprintf(pattern, sizeof pattern, "\"%s\":", key);
    const char* at = strstr(json, pattern);
    return at ? strtod(at + strlen(pattern), NULL) : 0.0;
}

static int fail(XeoIfcSession* session) {
    char* error = xeoifc_last_error_message(session); /* one line: "code: message (at path) (hint: ...)" */
    fprintf(stderr, "%s\n", error ? error : "unknown error");
    xeoifc_free_string(error);
    return 1;
}

#ifdef _WIN32
int wmain(int argc, wchar_t** argv) {
#else
int main(int argc, char** argv) {
#endif
    if (argc < 2) {
        fprintf(stderr, "usage: external_walls <model.ifc>\n");
        return 2;
    }
    char model[4096], folder[4096];
    if (!full_path(argv[1], model, sizeof model)) {
        fprintf(stderr, "cannot resolve input path\n");
        return 2;
    }
    for (char* c = model; *c; c++) {
        if (*c == '\\') *c = '/';
    }
    strcpy(folder, model);
    char* slash = strrchr(folder, '/');
    if (slash) slash[slash == folder || slash[-1] == ':' ? 1 : 0] = '\0';
    const char* name = slash ? model + (slash - folder) + 1 : model;

    XeoIfcSession* s = xeoifc_session_new();
    xeoifc_session_add_root(s, folder); /* the session reads only below this folder */
    const char* key = getenv("XEO_IFC_LICENSE_KEY");
    if (key && *key) xeoifc_set_licence_key(s, key, NULL);

    XeoIfcJob* job = xeoifc_load_start(s, model, "{\"docId\":\"m\"}", NULL);
    if (!job) return fail(s);
    const char* phase;
    uint32_t done, total;
    while (xeoifc_job_wait(s, job, 30, NULL) == XEOIFC_JOB_RUNNING) { /* returns as soon as the job ends */
        xeoifc_job_progress(job, &phase, &done, &total);
        printf("\r%s %u/%u   ", phase, done, total);
        fflush(stdout);
    }
    char* status = NULL;
    int state = xeoifc_job_poll(s, job, &status); /* the outcome: the error, or the statistics of the model */
    xeoifc_job_free(job);
    if (state != XEOIFC_JOB_DONE) {
        fprintf(stderr, "load failed: %s\n", status ? status : "");
        return 1;
    }
    const char* stats = strstr(status, "\"stats\":");
    stats = stats ? stats : status;
    printf("\r%s: %.0f elements, %.0f triangles, %.2f s\n", name, number_of(stats, "elements"), number_of(stats, "triangles"),
           number_of(status, "elapsedMs") / 1000.0);
    xeoifc_free_string(status);

    uint32_t* walls = NULL;
    size_t count = 0;
    if (xeoifc_query_ids(s, "m", "is IfcWall and Pset_WallCommon.IsExternal = true", &walls, &count) != XEOIFC_OK) return fail(s);
    for (size_t i = 0; i < count; i++) {
        char* wall = xeoifc_entity_text(s, "m", walls[i], "Name");
        char* storey = xeoifc_entity_text(s, "m", walls[i], "storey.Name");
        printf("  %s (%s)\n", *wall ? wall : "None", *storey ? storey : "None"); /* "" = no value, printed like Python */
        xeoifc_free_string(wall);
        xeoifc_free_string(storey);
    }
    if (count == 0) { /* An empty selection is refused: the export never silently writes the whole document. */
        xeoifc_free_u32(walls, count);
        puts("0 external walls; no export written (any existing external-walls.ifc is unchanged)");
        xeoifc_session_free(s);
        return 0;
    }

    uint8_t* out = NULL;
    size_t size = 0;
    int exported = xeoifc_export_entities(s, "m", walls, count, &out, &size);
    xeoifc_free_u32(walls, count);
    if (exported != XEOIFC_OK) return fail(s);
    FILE* file = fopen("external-walls.ifc", "wb");
    if (!file || fwrite(out, 1, size, file) != size) {
        fprintf(stderr, "cannot write external-walls.ifc\n");
        return 1;
    }
    fclose(file);
    const char* marker = "xeoIFC evaluation version";
    bool marked = false;
    for (size_t i = 0; !marked && i + strlen(marker) <= size; i++) marked = memcmp(out + i, marker, strlen(marker)) == 0;
    printf("%zu external walls -> external-walls.ifc (%zu KB)\n", count, size / 1024);
    printf("evaluation marker: %s\n", marked ? "True" : "False");
    xeoifc_free_bytes(out, size);
    xeoifc_session_free(s);
    return 0;
}
