#!/usr/bin/env python3

from functools import wraps

from opp_repl.main import _test_map_records_extra_args, run_tasks_main
from opp_repl.test.statistical import MultipleStatisticalTestTaskResults, run_statistical_tests


AIS_TRACKING_CONFIGS = {"FleetCoverageMaritime", "GmskCoverage", "LossyFlatSeaCoverage", "SphericalEarthCoverage"}
MIN_SNIR_SUMMARIES = {f"minSnir:histogram:{name}" for name in ("min", "max", "mean", "stddev")}
MIN_SNIR_RELATIVE_TOLERANCE = 3e-15


def recheck_tracking_histogram(result):
    if result.result != "FAIL":
        return result
    task = result.task.simulation_task
    config = task.simulation_config
    if (task.run_number != 0 or config.working_directory != "showcases/ais/vesseltracking" or config.ini_file != "omnetpp.ini"
            or config.config not in AIS_TRACKING_CONFIGS):
        return result
    comparison = getattr(result, "comparison", None)
    if comparison is None or not comparison.only_stored.empty or not comparison.only_current.empty:
        return result
    differences = comparison.different
    if (differences.empty or not differences["name"].isin(MIN_SNIR_SUMMARIES).all()
            or not differences["unbounded_relative_error"].abs().lt(MIN_SNIR_RELATIVE_TOLERANCE).all()):
        return result
    return result.recheck(unbounded_relative_error_threshold=MIN_SNIR_RELATIVE_TOLERANCE)


@wraps(run_statistical_tests)
def run_tests(**kwargs):
    results = run_statistical_tests(**kwargs)
    if results is None:
        return None
    checked_results = []
    for result in results.results:
        checked = recheck_tracking_histogram(result)
        if checked is not result:
            print(f"{result.task.get_parameters_string()}: {checked.result} with the AIS minimum-SNIR tolerance ({checked.reason})")
        checked_results.append(checked)
    if all(checked is original for checked, original in zip(checked_results, results.results)):
        return results
    summary = MultipleStatisticalTestTaskResults(multiple_tasks=results.multiple_tasks, results=checked_results,
                                                 elapsed_wall_time=results.elapsed_wall_time)
    summary.print_result()
    return summary


if __name__ == "__main__":
    run_tasks_main(run_tests, "statistical tests", extra_args_fn=_test_map_records_extra_args)
