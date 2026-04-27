# Autonomous Solar Panel Replacement Robot

## Overview

This project implements an autonomous robotic system capable of identifying, removing, and replacing solar panels using a servo-actuated gripper and finite state machine (FSM) control architecture. The system was designed for structured environments and integrates perception, control, and task sequencing to execute panel replacement with minimal human intervention.

The robot achieves **~85% task completion accuracy** across repeated trials.

---

<img width="183" height="172" alt="thumbnail" src="https://github.com/user-attachments/assets/b8c0e545-7df9-4a03-9727-7b7014d1bef5" />


## Key Features

* **Finite State Machine (FSM) Control**
  Structured task execution pipeline for panel detection, pickup, transport, and placement.

* **Autonomous Navigation**
  Line-following algorithms enable reliable traversal across predefined paths.

* **Manipulation System**
  Servo-actuated gripper for precise panel handling and placement.

* **User Interaction**
  IR remote interface for manual override and command control.

---

## System Architecture

The robot operates through a modular pipeline:

1. **Navigation Layer**

   * Line-following using sensor feedback
   * Path correction and stability control

2. **Control Logic (FSM)**

   * State transitions: Idle → Detect → Pickup → Transport → Place → Reset
   * Handles error recovery and task sequencing

3. **Manipulation**

   * Servo-controlled gripper for object interaction
   * Timed actuation and positioning control

---

## Technologies Used

* **Languages:** C/C++
* **Hardware:** Microcontroller-based robotic platform, servo motors, IR receiver, line sensors
* **Tools:** Git for version control

---

## Results

* Achieved **85% successful panel replacement rate** across multiple test runs
* Demonstrated reliable navigation and manipulation in structured environments
* Successfully integrated sensing, control, and actuation into a cohesive autonomous system

---

## Challenges & Learnings

* Designing a robust FSM to handle real-world edge cases and failure states
* Tuning line-following algorithms for stability under varying surface conditions
* Synchronizing navigation and manipulation for precise task execution

---

## Future Improvements

* Add computer vision for dynamic panel detection
* Improve grasping robustness with feedback-based control
* Implement obstacle avoidance and dynamic path planning
* Increase accuracy through sensor fusion and closed-loop control

---

## Demo

*(Add a video or GIF here if available — highly recommended)*

---

## Repository Structure

```
/src        # Core control logic and FSM implementation  
/include    # Header files  
/hardware   # Wiring diagrams and hardware setup (optional)  
/docs       # Additional documentation  
```

---

## Author

Vivek Reddy Kasireddy
Worcester Polytechnic Institute (WPI)
