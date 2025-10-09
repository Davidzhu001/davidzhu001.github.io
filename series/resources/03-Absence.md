---
title: 3. 需求分析
date: 2024-12-04 15:32:51
---



## 1. Project Overview
The application is a cross-platform solution for iOS, Android, and Windows, providing survey functionality, user data collection, energy consumption calculations, third-party API integration, and basic CRM features. The frontend will use Flutter for a unified codebase, supplemented with native Swift (iOS) and Kotlin (Android) components for platform-specific optimizations. The backend will be developed using Rust (Actix/Axum) for high performance or Ruby on Rails for rapid iteration, with PostgreSQL for data storage. This quotation adjusts the development timeline to 8-12 weeks.

## 2. Quotation Breakdown

### 2.1 Development Costs
(e.g., extensive UI polish, prolonged maintenance) while preserving core functionality. The timeline is compressed to 8-12 weeks through parallel development and efficient task prioritization.

| **Module**                     | **Description**                                                                 | **Estimated Hours** | **Cost (USD)** |
|-------------------------------|---------------------------------------------------------------------------------|---------------------|----------------|
| **Survey Module**             | Survey creation, data collection, aggregation, analysis, and export functionality | 180                 |          |
| **User Data Module**          | Secure collection and storage of user data with consent                         | 140                 |        |
| **Energy Calculator Module**  | Energy consumption calculator with input interface, charts, and cloud sync       | 220                 |        |
| **Open API for Banks**        | RESTful API for secure data access and integration with third-party systems      | 160                 |        |
| **Basic CRM Functions**       | User interaction tracking, segmentation, notifications, and referral system      | 200                 |       |
| **Frontend UI Development**   | Flutter-based UI with native Swift/Kotlin components for iOS/Android             | 280                 |        |
| **Backend Development**       | RESTful API with Rust or Ruby on Rails, database setup, cloud sync              | 240                 |        |
| **Cross-Platform Optimization**| Platform-specific testing and optimizations for iOS, Android, and Windows        | 100                 |         |
| **Testing and QA**            | Unit, integration, and user acceptance testing across all platforms             | 80                  |        |
| **Deployment and Maintenance** | Initial deployment and 1 month of maintenance support                           | 40                  |         |

**Estimated Timeline**: 8-12 weeks

### 2.2 Assumptions
- **Frontend**: Flutter for cross-platform UI, with minimal native Swift (iOS) and Kotlin (Android) for critical features (e.g., location services). Windows app uses Flutter’s desktop support with basic optimizations.
- **Backend**: Rust (Actix/Axum) prioritized for performance to meet the compressed timeline; Ruby on Rails as a fallback for rapid prototyping if needed.
- **Database**: PostgreSQL for efficient data storage (user data, survey responses, CRM records).
- **API Authentication**: OAuth 2.0 for secure third-party access.
- **Cloud Synchronization**: Firebase for cost-effective cloud storage and sync of energy calculator results.
- **Charts**: Flutter’s `fl_chart` package for bar/pie chart visualizations to reduce development time.
- **Export Functionality**: Simplified CSV export (Excel export optional to save time).
- **Security**: HTTPS, platform-specific secure storage (Keychain for iOS, Keystore for Android), and compliance with platform privacy policies.
- **Maintenance**: On 2025-09-28 Meeting with them.
- **Optimization**: Parallel development of frontend and backend, reuse of UI components, and streamlined testing to meet the 8-12 week timeline.

## 3. Required Interfaces
The application will feature a minimal set of responsive, platform-optimized interfaces to reduce development time while ensuring functionality across iOS, Android, and Windows.

| **Interface**                     | **Description**                                                                 |
|-----------------------------------|---------------------------------------------------------------------------------|
| **Home Dashboard**                | Main landing page with access to all modules and basic user profile overview.   |
| **Survey Creation Interface**     | Simplified form for creating surveys with question type selection.              |
| **Survey Response Interface**     | User-facing interface for answering surveys with basic input validation.        |
| **Survey Results Interface**      | Displays aggregated survey data with CSV export and basic charts.               |
| **User Profile Interface**        | Displays collected user data and simplified consent management.                |
| **Energy Calculator Interface**   | Input form for energy consumption data with results and charts.                 |
| **CRM Dashboard**                 | Overview of user interactions, segmentation, and referral metrics.              |
| **Referral Program Interface**    | Interface for sharing referral links and viewing points/rewards.                |
| **Notifications Interface**       | Displays targeted notifications with basic communication history.               |



## 4. Menu Structure
The menu is streamlined for efficient navigation across mobile (iOS/Android) and desktop (Windows) platforms, using a bottom navigation bar (mobile) or sidebar (Windows).

### 4.1 Primary Menu
The primary menu is accessible from the Home Dashboard and designed for simplicity.

1. **Home**
   - Quick access to modules and basic user profile overview.
2. **Surveys**
   - Access to survey creation, response, and results.
3. **Energy Calculator**
   - Interface for energy consumption calculations and recommendations.
4. **Profile & CRM**
   - Combined user profile, consent management, and CRM/referral features.

### 4.2 Secondary Menu (Sub-Features)
Secondary functionalities are grouped to minimize interface complexity and development effort.

### 4.3 Functions BreakDown


| **Operation End** | **Primary Menu** | **Secondary Menu** | **Function Points** |
|-------------------|------------------|---------------------|---------------------|
| Mobile & Desktop App | Account Management | Login Module | User authentication with email/password |
| | | | Support for single sign-on (SSO) integration |
| | | | Session management and token-based authentication |
| | | Consent Management | Display data collection consent form |
| | | | Allow users to toggle consent for data types (e.g., location, device info) |
| | | | Store and update consent preferences |
| | Survey Module | Create Survey | Form for creating single-choice questions |
| | | | Form for creating multiple-choice questions |
| | | | Form for creating open-ended questions |
| | | | Form for creating scale-based questions |
| | | | Validation for survey question inputs |
| | | Take Survey | Display active surveys with pagination |
| | | | Input validation for user responses |
| | | | Real-time submission of responses |
| | | | Progress indicator for multi-question surveys |
| | | View Results | Aggregate survey responses in real-time |
| | | | Display results in bar charts |
| | | | Display results in pie charts |
| | | | Export survey results to CSV |
| | Energy Calculator | Input Form | Input fields for power (W) |
| | | | Input fields for usage duration (h) |
| | | | Input fields for device quantity |
| | | | Input validation for numerical values |
| | | Results View | Calculate total energy consumption (kWh) |
| | | | Calculate inverter/battery capacity |
| | | | Display energy-saving recommendations |
| | | | Visualize results in bar charts |
| | | | Visualize results in pie charts |
| | | Export Data | Generate CSV file for calculation results |
| | | | Download functionality for CSV files |
| | | Sync Data | Local storage for offline calculations |
| | | | Cloud synchronization with Firebase |
| | | | Toggle for enabling/disabling cloud sync |
| | User Profile | Data Overview | Display collected phone number |
| | | | Display collected device information |
| | | | Display collected usage duration |
| | | | Display collected geographic location (if authorized) |
| | | Consent Settings | Interface to view current consent status |
| | | | Toggle switches for updating consent preferences |
| | | | Save updated consent settings to backend |
| | CRM & Referrals | User Interactions | Track user interaction history (e.g., survey completions, calculator usage) |
| | | | Display communication records (e.g., notifications sent) |
| | | Customer Segmentation | Filter users by survey participation |
| | | | Filter users by energy usage patterns |
| | | | Filter users by referral activity |
| | | Customer Profile | Store and display detailed customer demographic data |
| | | | Update customer profile information |
| | | Customer Knowledge | Analyze user behavior based on survey and usage data |
| | | | Generate insights from customer interactions |
| | | Customer Value | Calculate customer lifetime value based on usage and referrals |
| | | | Display value metrics in dashboard |
| | | Customer Satisfaction | Collect feedback through post-interaction surveys |
| | | | Display satisfaction scores |
| | | Customer Development | Suggest personalized energy-saving plans |
| | | | Track development of customer engagement |
| | | Customer Retention | Implement retention campaigns based on usage patterns |
| | | | Send retention-focused notifications |
| | | Customer Acquisition | Track new users from referral links |
| | | | Analyze acquisition channels |
| | | Customer Profitability | Calculate profitability based on energy usage and referrals |
| | | | Display profitability reports |
| | | Customization | Allow users to customize dashboard layout |
| | | | Support personalized notification preferences |
| | | Referral Program | Generate unique referral links for sharing |
| | | | Native sharing integration (iOS Share Sheet, Android Intent) |
| | | | Display user points balance |
| | | | Interface for redeeming points for rewards (e.g., discounts) |
| | | | Real-time tracking of referral activities |
| | | Notifications | Display targeted notifications |
| | | | Support for push notifications (iOS/Android) |
| | | | View notification history |
| Backend Services | Open API for Banks | API Endpoints | Endpoint for retrieving user energy data |
| | | | Endpoint for retrieving calculation results |
| | | | Endpoint for retrieving historical records |
| | | Authentication | OAuth 2.0 token generation and validation |
| | | | API rate limiting and access control |
| | Database | Data Storage/Retrieval | Store survey responses in PostgreSQL |
| | | | Store user data (phone, device info, location) |
| | | | Store CRM interaction records |
| | | | Store referral points and reward data |
| | | Data Export | Backend logic for CSV generation |
| | | | API endpoint for triggering data exports |
| | Cloud Sync | Data Synchronization | Firebase setup for cloud storage |
| | | | Sync energy calculator results to cloud |
| | | | Offline data caching and sync queue |
| | Platform Optimization | Cross-Platform Support | Optimize UI for iOS (Cupertino widgets) |
| | | | Optimize UI for Android (Material Design) |
| | | | Optimize UI for Windows (adaptive layouts) |
| | | | Native Swift integration for iOS location services |
| | | | Native Kotlin integration for Android device info |
| | Testing & QA | Functional Testing | Unit tests for frontend components |
| | | | Integration tests for API endpoints |
| | | | User acceptance testing across platforms |
| | | | Performance testing for cloud sync |
| | Deployment | Initial Deployment | Build and deploy to App Store (iOS) |
| | | | Build and deploy to Google Play (Android) |
| | | | Build and deploy to Windows Store |
| | Maintenance | Post-Launch Support | Bug fixes for 1 month post-launch |
| | | | Minor updates based on user feedback |


#### Home
- **Profile Summary**: View basic user details and recent activities.
- **Quick Links**: Access to surveys, calculator, and referral program.

#### Surveys
- **Create Survey**: Simplified form for single-choice, multiple-choice, open-ended, and scale-based questions.
- **Take Survey**: Interface for responding to surveys with platform-optimized inputs.
- **View Results**: Aggregated data with basic bar/pie charts and CSV export.

#### Energy Calculator
- **Input Form**: Enter power (W), usage duration (h), and device quantity.
- **Results View**: Display energy consumption (kWh), recommendations, and charts.
- **Export Data**: CSV download of results (Excel optional to save time).
- **Sync Data**: Cloud sync with toggle for offline mode.

#### Profile & CRM
- **Data Overview**: View collected data (phone number, device info, location) with basic consent settings.
- **User Interactions**: View simplified interaction history and segmentation.
- **Referral Program**: Share referral links via native sharing and track points.
- **Notifications**: View targeted notifications with push support for iOS/Android.

## 5. Technical Considerations
- **Frontend**:
  - **Flutter**: Unified codebase for iOS, Android, and Windows, using `fl_chart` for visualizations and `csv` for exports.
  - **Native Components**: Minimal use of Swift (iOS) and Kotlin (Android) for location and device info to reduce costs.
  - **UI Design**: Simplified Material Design (Android) and Cupertino (iOS) widgets, with adaptive layouts for Windows.
- **Backend**:
  - **Rust (Preferred)**: Actix/Axum for high-performance APIs, using `serde` for JSON and `sqlx` for PostgreSQL.
  - **Ruby on Rails (Fallback)**: For rapid development if timeline constraints tighten, using `devise` for authentication.
  - **Database**: PostgreSQL for efficient, structured data storage.
- **API**: RESTful endpoints with OAuth 2.0 for secure bank integration.
- **Cloud Sync**: Firebase for cost-effective storage and sync, with offline support via Flutter’s local storage.
- **Security**: HTTPS, encrypted storage (Keychain for iOS, Keystore for Android), and compliance with platform privacy policies.
- **Push Notifications**: Firebase Cloud Messaging for iOS/Android notifications in the CRM module.
- **Optimization**: Reuse UI components, limit custom animations, and focus on core functionality to meet timeline and budget.

## 6. Next Steps
- **Technology Decision**: Confirm Rust vs. Ruby on Rails based on performance needs and timeline.
- **Requirement Finalization**: Validate streamlined interfaces and menu with stakeholders.
- **Prototype Development**: Create a Flutter-based prototype for rapid user feedback.
- **Development Kickoff**: Initiate parallel frontend/backend development with weekly sprints.
- **Testing and Deployment**: Conduct focused testing (unit, integration, platform-specific) for deployment within 8-12 weeks.

For further details or to proceed, please contact the development team to finalize the scope and timeline.