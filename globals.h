#pragma once

class RMC2;

// Shared system instance used across the app/tests.
// This is a function (lazy-init) so the RMC2 constructor won't run before main().
RMC2& rmc2();
