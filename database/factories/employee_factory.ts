import factory from '@adonisjs/lucid/factories'
import Employee from '#models/employee'
import { DateTime } from 'luxon' // তারিখ হ্যান্ডেল করার জন্য লাক্সন লাইব্রেরি


export const EmployeeFactory = factory
  .define(Employee, async ({ faker }) => {
    return {
       // faker.person.fullName() অটোমেটিক একটা মানুষের নাম দিবে (যেমন: John Doe)
      name: faker.person.fullName(),
      
      // faker.date.past() দিয়ে পেছনের যেকোনো একটি তারিখ জেনারেট করছি
      joiningDate: DateTime.fromJSDate(faker.date.past()), 
      
      // faker.person.jobTitle() দিয়ে চাকরির পদের নাম দিবে (যেমন: Software Engineer)
      designation: faker.person.jobTitle(),
      
      // প্রশ্নের শর্ত অনুযায়ী স্যালারি পজিটিভ হতে হবে। 
      // তাই আমরা ২০০০০ থেকে ১ লাখের মধ্যে একটি সংখ্যা নিচ্ছি।
      salary: faker.number.float({ min: 20000, max: 100000, fractionDigits: 2 }),
      
      // এমপ্লয়ির ইমেইল অ্যাড্রেস জেনারেট করছি
      email: faker.internet.email().toLowerCase(),
      
      // বাসার ঠিকানা জেনারেট করছি
      address: faker.location.streetAddress(),
    }
  })
  .build()