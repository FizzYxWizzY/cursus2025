*This project has been created as part of the 42 curriculum by miflury.*

## Description

This project is part of the 42 curriculum and focuses on understanding system administration fundamentals through the setup and configuration of a Linux-based operating system inside a virtual machine.

The main goal of the project is to install, configure, and secure a Linux system while following strict rules regarding partitioning, services, security policies, and user management. It aims to develop practical knowledge of operating systems, virtualization, security mechanisms, and system services.

## Project Overview and Design Choices

### Operating System Choice

For this project, **Debian** was chosen as the operating system.

#### Debian – Pros
- Stable and reliable with long-term support
- Large and well-documented package repositories
- Lightweight and well-suited for servers
- Simpler default security configuration for beginners

#### Debian – Cons
- Slightly older packages compared to rolling-release distributions
- Less enterprise-oriented than Rocky Linux

### Debian vs Rocky Linux

| Debian | Rocky Linux |
|------|------------|
| Community-driven | Enterprise-focused (RHEL-compatible) |
| Lightweight and flexible | Strong enterprise stability |
| Uses APT package manager | Uses DNF/YUM |
| Ideal for learning fundamentals | Ideal for enterprise environments |

### Security Framework: AppArmor vs SELinux

- **AppArmor** was used in this project.
- AppArmor provides an easier learning curve with profile-based security.
- SELinux offers more granular control but is more complex to configure.

| AppArmor | SELinux |
|--------|---------|
| Profile-based | Policy-based |
| Easier to configure | More powerful but complex |
| Good for beginners | Enterprise-grade security |

### Firewall Choice: UFW vs firewalld

- **UFW (Uncomplicated Firewall)** was selected.
- It is simple, readable, and sufficient for this project’s needs.

| UFW | firewalld |
|----|-----------|
| Simple CLI | Zone-based system |
| Beginner-friendly | More flexible |
| Debian-friendly | Enterprise-oriented |

### Virtualization Platform: VirtualBox vs UTM

- **VirtualBox** was used for this project.

| VirtualBox | UTM |
|-----------|-----|
| Cross-platform | macOS-focused |
| Widely documented | Apple Silicon optimized |
| Stable and mature | Lightweight |

### System Setup Choices

- **Partitioning**: Manual partitioning with separate logical volumes for system stability.
- **User Management**: Creation of a non-root user with sudo privileges.
- **Security Policies**: AppArmor enabled, firewall configured, strong password policies applied.
- **Services Installed**: Only necessary services to reduce attack surface (e.g., SSH).

## Instructions

### Requirements
- VirtualBox installed
- Linux ISO (Debian)
- Minimum system resources as defined by the project subject

### Installation
1. Create a new virtual machine in VirtualBox.
2. Attach the Debian ISO.
3. Follow the installer steps with manual partitioning.
4. Configure users, hostname, and security options as required.

### Compilation / Execution
No compilation is required. The project is evaluated by inspecting the system configuration and behavior.

### Connection
To connect to the vm via ssh, use:
```bash
ssh user@ip_vm -p 4242
```

## Resources

### Technical References

- Debian Official Documentation
  https://www.debian.org/doc/

- Rocky Linux Documentation
  https://docs.rockylinux.org/

- Linux Filesystem Hierarchy Standard (FHS)
  https://refspecs.linuxfoundation.org/FHS_3.0/fhs-3.0.html

- AppArmor Documentation
  https://gitlab.com/apparmor/apparmor/-/wikis/home

- SELinux Documentation
  https://selinuxproject.org/page/Main_Page

- UFW Documentation
  https://help.ubuntu.com/community/UFW

- firewalld Documentation
  https://firewalld.org/documentation/

- VirtualBox User Manual
  https://www.virtualbox.org/manual/

- UTM Documentation
  https://mac.getutm.app/documentation/

### AI Usage

Artificial Intelligence tools were used during the development of this project for the following purposes:

- Assisting with documentation structure and wording (README creation)

AI was **not used** to generate or copy configuration files.
All system configurations, commands, and decisions were manually implemented and verified by the project author.
