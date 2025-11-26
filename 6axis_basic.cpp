#include <iostream>
#include <vector>

#include <placo/model/robot_wrapper.h>
#include <placo/kinematics/kinematics_solver.h>
#include <placo/kinematics/frame_task.h>

int main() {
    // Loading the robot model
    placo::model::RobotWrapper robot("models/6axis", 2);

    // Creating the solver
    placo::kinematics::KinematicsSolver solver(robot);
    solver.mask_fbase(true);

    Eigen::Affine3d T_world_end = Eigen::Affine3d::Identity();
    placo::kinematics::FrameTask effector_task = solver.add_frame_task("effector", T_world_end);
    effector_task.configure("effector", "soft", 1.0, 1.0);

    // auto viz = robot_viz(robot);

    double t = 0.0;
    double dt = 0.01;
    solver.dt = dt;

    std::vector<Eigen::VectorXd> trajectory;

    while(t < 1.0) {
        t += dt;

        // Updating the target
        Eigen::Affine3d T_target = Eigen::Affine3d::Identity();
        T_target(0, 3) = 1.25;
        T_target(1, 3) = std::sin(t);
        T_target(2, 3) = 1.0;
        effector_task.set_T_world_frame(T_target);

        // Solving the IK
        solver.solve(true);
        robot.update_kinematics();

        // Displaying the robot, effector and target
        // viz.display(robot.state.q);
        // robot_frame_viz(robot, "effector");
        // frame_viz("target", effector_task.T_world_frame);

        trajectory.push_back(robot.state.q);
    }

    std::cout << "Computed trajectory with " << trajectory.size() << " steps." << std::endl;
    for (const auto& q : trajectory) {
        std::cout << q.transpose() << std::endl;
    }
    
}


// robot = placo.RobotWrapper("../models/6axis", placo.Flags.ignore_collisions)

// # Creating the solver
// solver = placo.KinematicsSolver(robot)
// solver.mask_fbase(True)

// effector_task = solver.add_frame_task("effector", np.eye(4))
// effector_task.configure("effector", "soft", 1.0, 1.0)

// viz = robot_viz(robot)

// t = 0
// dt = 0.01
// solver.dt = dt


// @schedule(interval=dt)
// def loop():
//     global t
//     t += dt

//     # Updating the target
//     effector_task.T_world_frame = tf.translation_matrix([1.25, np.sin(t), 1.0])

//     # Solving the IK
//     solver.solve(True)
//     robot.update_kinematics()

//     # Displaying the robot, effector and target
//     viz.display(robot.state.q)
//     robot_frame_viz(robot, "effector")
//     frame_viz("target", effector_task.T_world_frame)


// run_loop()
